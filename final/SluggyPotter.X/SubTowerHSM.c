/****************************************************************************
 * File:   SubTowerHSM.c
 * Description:
 *   2-Pass Slime Tower Engagement + Two-Edge Banner Centering Sub-HSM:
 *     1. Tower_ReversePreScan:    Backs up ~4.5" along boundary so Hole #1
 *                                 is guaranteed ahead of V-8, and resets latch.
 *     2. Tower_CrawlFindRim:      Pre-spins flywheels (TOWER_SHOOTER_PWM) and
 *                                 creeps CW at 24% until V-8 sees bright rim.
 *     3. Tower_CrawlFindBanner:   Creeps CW at 22% across tower body until V-8
 *                                 drops into Leading Edge 1 of dark banner.
 *     4. Tower_ScanFwdPastEdge:   Creeps CW (+20%) across banner until V-8 exits
 *                                 Trailing Edge 2 (BANNER_LOST) -> logs wFwdMs.
 *     5. Tower_ScanRevFindBanner: Reverses CW (-20%) to re-enter Trailing Edge 2.
 *     6. Tower_ScanRevPastEdge:   Reverses CW (-20%) across banner back to
 *                                 Leading Edge 1 (BANNER_LOST) -> logs wRevMs.
 *     7. Tower_CenterToMidpoint:  Advances CW (+20%) for avg/2 + lag + trim to
 *                                 park the barrel dead-center before firing.
 *     8. Tower_SpinUp + Burst:    Settles flywheels and fires 2 balls using the
 *                                 45-deg clamped MG90S gate (Y-07).
 *     9. Tower_LeaveCooldown:     Drives CW for 1.4 s (~18") past this tower so
 *                                 the next search locks onto a DIFFERENT tower.
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SluggyHSM.h"
#include "SubTowerHSM.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define TOWER_REVERSE_SPEED     -32     /* Reverse pre-scan speed (%) */
#define TOWER_REVERSE_MS        350     /* ~4.5 in backup along tape */
#define TOWER_CRAWL_RIM_SPEED   24      /* Slow CW crawl looking for bright rim */
#define TOWER_CRAWL_BANNER_SPD  22      /* Slower CW crawl to lock leading edge */
#define TOWER_CRAWL_TIMEOUT_MS  2500    /* Safety abort if rim/banner missed */

#define TOWER_EDGE_SCAN_SPEED   20      /* Slow forward/reverse edge scan speed (%) */
#define TOWER_MIN_STRIPE_MS     80      /* Minimum valid banner chord time (ms) */
#define TOWER_MAX_STRIPE_MS     600     /* Max banner chord time before edge cap (ms) */
#define TOWER_REV_REACQUIRE_MS  450     /* Max reverse time to re-enter banner (ms) */
#define TOWER_REACQUIRE_LAG_MS  35      /* Reversal backlash/hysteresis compensation (ms) */

#define TOWER_SETTLE_SPIN_MS    300     /* Extra flywheel settle (already spun up) */
#define TOWER_GATE_WIGGLE_MS    60      /* 5-deg micro-twitch inside 45-deg span */
#define TOWER_GATE_FEED_MS      300     /* 45-deg open hold time */
#define TOWER_GATE_RETURN_MS    250     /* Close gate to 1500 us */
#define TOWER_RELOAD_WAIT_MS    200     /* Pause between burst balls */
#define TOWER_SHOTS_PER_VOLLEY  2       /* 1 required + 1 spare insurance */

#define TOWER_LEAVE_SPEED       50      /* Cruise speed leaving scored tower (%) */
#define TOWER_LEAVE_COOLDOWN_MS 1400    /* ~18 in CW travel past 12" tower */

typedef enum {
    InitPSubState,
    Tower_ReversePreScan,
    Tower_CrawlFindRim,
    Tower_CrawlFindBanner,
    Tower_ScanFwdPastEdge,
    Tower_ScanRevFindBanner,
    Tower_ScanRevPastEdge,
    Tower_CenterToMidpoint,
    Tower_SpinUp,
    Tower_GateWiggle,
    Tower_GateFeed,
    Tower_GateReturn,
    Tower_ReloadWait,
    Tower_LeaveCooldown,
} SubTowerHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Tower_ReversePreScan",
	"Tower_CrawlFindRim",
	"Tower_CrawlFindBanner",
	"Tower_ScanFwdPastEdge",
	"Tower_ScanRevFindBanner",
	"Tower_ScanRevPastEdge",
	"Tower_CenterToMidpoint",
	"Tower_SpinUp",
	"Tower_GateWiggle",
	"Tower_GateFeed",
	"Tower_GateReturn",
	"Tower_ReloadWait",
	"Tower_LeaveCooldown",
};


/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static SubTowerHSMState_t CurrentState = InitPSubState;
static uint8_t  shotsInVolley = 0;
static uint32_t tEdgeStartMs  = 0;
static uint16_t wFwdMs        = 200;
static uint16_t wRevMs        = 200;

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

/*
 * Keeps CW alignment parallel along the inner tape edge during slow forward
 * crawl and cooldown departure without crossing outside the 2" boundary.
 */
static void ApplyGuidedDriveCW(uint8_t tapeMask, int8_t baseSpeed)
{
    uint8_t fl = (tapeMask & TAPE_FL_MASK) != 0;
    uint8_t fr = (tapeMask & TAPE_FR_MASK) != 0;

    if (!fl && fr) {
        // Overhang guard: pull right away from outer border
        Sluggy_Drive(baseSpeed + 10, (baseSpeed > 12) ? (baseSpeed - 12) : 0);
    } else if (fl && !fr) {
        // Parallel straddle
        Sluggy_Drive(baseSpeed, baseSpeed);
    } else if (fl && fr) {
        // Corner tape encountered -> gentle right trim
        Sluggy_Drive(baseSpeed, -baseSpeed);
    } else {
        // Slightly inside white field -> gentle left bias toward tape
        Sluggy_Drive((baseSpeed > 6) ? (baseSpeed - 6) : 0, baseSpeed + 6);
    }
}

/*
 * Keeps CW alignment parallel along the inner tape edge while reversing
 * slowly across the banner during two-edge scanning.
 */
static void ApplyGuidedReverseCW(uint8_t tapeMask, int8_t revSpeedMag)
{
    uint8_t fl = (tapeMask & TAPE_FL_MASK) != 0;
    uint8_t fr = (tapeMask & TAPE_FR_MASK) != 0;
    uint8_t rl = (tapeMask & TAPE_RL_MASK) != 0;
    uint8_t rr = (tapeMask & TAPE_RR_MASK) != 0;

    if ((!rl && rr) || (!fl && fr)) {
        // Tail/nose stepped outside 2" tape toward outer border -> swing tail inward
        Sluggy_Drive(-(revSpeedMag + 8), -((revSpeedMag > 10) ? (revSpeedMag - 10) : 0));
    } else if (rl && !rr) {
        // Rear parallel straddle along inner tape edge
        Sluggy_Drive(-revSpeedMag, -revSpeedMag);
    } else if (rl && rr) {
        // Perpendicular corner behind -> straight slow backup
        Sluggy_Drive(-revSpeedMag, -revSpeedMag);
    } else {
        // Both rear sensors inside white field -> gentle bias swinging tail toward tape
        Sluggy_Drive(-((revSpeedMag > 4) ? (revSpeedMag - 4) : 0), -(revSpeedMag + 4));
    }
}

static uint16_t ClampBannerChordMs(uint32_t elapsedMs)
{
    if (elapsedMs < TOWER_MIN_STRIPE_MS) {
        elapsedMs = TOWER_MIN_STRIPE_MS;
    } else if (elapsedMs > TOWER_MAX_STRIPE_MS) {
        elapsedMs = TOWER_MAX_STRIPE_MS;
    }
    return (uint16_t)elapsedMs;
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitSubTowerHSM(void)
{
    ES_Event returnEvent;

    shotsInVolley = 0;
    tEdgeStartMs  = 0;
    wFwdMs        = 200;
    wRevMs        = 200;
    CurrentState  = InitPSubState;
    returnEvent   = RunSubTowerHSM(INIT_EVENT);
    if (returnEvent.EventType == ES_NO_EVENT) {
        return TRUE;
    }
    return FALSE;
}

ES_Event RunSubTowerHSM(ES_Event ThisEvent)
{
    uint8_t makeTransition = FALSE;
    SubTowerHSMState_t nextState = CurrentState;

    ES_Tattle();

    switch (CurrentState) {
    case InitPSubState:
        if (ThisEvent.EventType == ES_INIT) {
            shotsInVolley = 0;
            wFwdMs        = 200;
            wRevMs        = 200;
            if (Sluggy_IsBannerActive()) {
                BannerChecker_EnableEdgeScanMode(TRUE);
                Sluggy_SetLauncherPower(TOWER_SHOOTER_PWM);
                nextState = Tower_ScanFwdPastEdge;
            } else {
                nextState = Tower_ReversePreScan;
            }
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
        }
        break;

    case Tower_ReversePreScan:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Back up ~4.5" along boundary so Hole #1 is never skipped at cruise speed
            BannerChecker_ResetTowerLatch();
            Sluggy_Drive(TOWER_REVERSE_SPEED, TOWER_REVERSE_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, TOWER_REVERSE_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Tower_CrawlFindRim;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            BannerChecker_ResetTowerLatch();
            break;

        default:
            break;
        }
        break;

    case Tower_CrawlFindRim:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Pre-spin dual flywheels for 10" tower height while creeping forward
            Sluggy_SetLauncherPower(TOWER_SHOOTER_PWM);
            ApplyGuidedDriveCW(Sluggy_GetCachedTapeMask(), TOWER_CRAWL_RIM_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, TOWER_CRAWL_TIMEOUT_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            ApplyGuidedDriveCW((uint8_t)ThisEvent.EventParam, TOWER_CRAWL_RIM_SPEED);
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case TOWER_BODY_SEEN:
            nextState = Tower_CrawlFindBanner;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case BANNER_FOUND:
            nextState = Tower_ScanFwdPastEdge;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                // Rim not reacquired -> stop launcher and let SluggyHSM resume search
                Sluggy_StopMotors();
                Sluggy_SetLauncherPower(0);
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            break;

        default:
            break;
        }
        break;

    case Tower_CrawlFindBanner:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            BannerChecker_EnableEdgeScanMode(TRUE);
            ApplyGuidedDriveCW(Sluggy_GetCachedTapeMask(), TOWER_CRAWL_BANNER_SPD);
            ES_Timer_InitTimer(NAV_TIMER, TOWER_CRAWL_TIMEOUT_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            ApplyGuidedDriveCW((uint8_t)ThisEvent.EventParam, TOWER_CRAWL_BANNER_SPD);
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case BANNER_FOUND:
            // Leading Edge 1 found -> begin two-edge forward/reverse scan
            nextState = Tower_ScanFwdPastEdge;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                Sluggy_SetLauncherPower(0);
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    case Tower_ScanFwdPastEdge:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            tEdgeStartMs = ES_Timer_GetTime();
            Sluggy_SetLauncherPower(TOWER_SHOOTER_PWM);
            BannerChecker_EnableEdgeScanMode(TRUE);
            ApplyGuidedDriveCW(Sluggy_GetCachedTapeMask(), TOWER_EDGE_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, TOWER_MAX_STRIPE_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            ApplyGuidedDriveCW((uint8_t)ThisEvent.EventParam, TOWER_EDGE_SCAN_SPEED);
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case BANNER_LOST:
            wFwdMs = ClampBannerChordMs(ES_Timer_GetTime() - tEdgeStartMs);
            Sluggy_StopMotors();
            nextState = Tower_ScanRevFindBanner;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                wFwdMs = ClampBannerChordMs(ES_Timer_GetTime() - tEdgeStartMs);
                Sluggy_StopMotors();
                nextState = Tower_ScanRevFindBanner;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    case Tower_ScanRevFindBanner:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            ApplyGuidedReverseCW(Sluggy_GetCachedTapeMask(), TOWER_EDGE_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, TOWER_REV_REACQUIRE_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            ApplyGuidedReverseCW((uint8_t)ThisEvent.EventParam, TOWER_EDGE_SCAN_SPEED);
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case BANNER_FOUND:
            nextState = Tower_ScanRevPastEdge;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                // Re-entry missed -> fall back to forward chord width
                wRevMs = wFwdMs;
                Sluggy_StopMotors();
                nextState = Tower_CenterToMidpoint;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    case Tower_ScanRevPastEdge:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            tEdgeStartMs = ES_Timer_GetTime();
            ApplyGuidedReverseCW(Sluggy_GetCachedTapeMask(), TOWER_EDGE_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, TOWER_MAX_STRIPE_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            ApplyGuidedReverseCW((uint8_t)ThisEvent.EventParam, TOWER_EDGE_SCAN_SPEED);
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case BANNER_LOST:
            wRevMs = ClampBannerChordMs(ES_Timer_GetTime() - tEdgeStartMs);
            Sluggy_StopMotors();
            nextState = Tower_CenterToMidpoint;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                wRevMs = ClampBannerChordMs(ES_Timer_GetTime() - tEdgeStartMs);
                Sluggy_StopMotors();
                nextState = Tower_CenterToMidpoint;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    case Tower_CenterToMidpoint:
        switch (ThisEvent.EventType) {
        case ES_ENTRY: {
            uint16_t avgWidthMs = (uint16_t)((wFwdMs + wRevMs) / 2U);
            int32_t  centerMs   = (int32_t)(avgWidthMs / 2U) +
                                  (int32_t)TOWER_REACQUIRE_LAG_MS +
                                  (int32_t)BANNER_CENTER_TRIM_MS;
            if (centerMs < 30) {
                centerMs = 30;
            } else if (centerMs > 450) {
                centerMs = 450;
            }
            ApplyGuidedDriveCW(Sluggy_GetCachedTapeMask(), TOWER_EDGE_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, (uint16_t)centerMs);
            break;
        }

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            ApplyGuidedDriveCW((uint8_t)ThisEvent.EventParam, TOWER_EDGE_SCAN_SPEED);
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                nextState = Tower_SpinUp;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    case Tower_SpinUp:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_StopMotors();
            Sluggy_SetLauncherPower(TOWER_SHOOTER_PWM);
            ES_Timer_InitTimer(LAUNCHER_TIMER, TOWER_SETTLE_SPIN_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                nextState = Tower_GateWiggle;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(LAUNCHER_TIMER);
            break;

        default:
            break;
        }
        break;

    case Tower_GateWiggle:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_SetFeederServo(GATE_WIGGLE_US);
            ES_Timer_InitTimer(LAUNCHER_TIMER, TOWER_GATE_WIGGLE_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                nextState = Tower_GateFeed;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(LAUNCHER_TIMER);
            break;

        default:
            break;
        }
        break;

    case Tower_GateFeed:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Rotate MG90S exactly 45 deg open (1950 us clamped)
            Sluggy_SetFeederServo(GATE_FEED_US);
            ES_Timer_InitTimer(LAUNCHER_TIMER, TOWER_GATE_FEED_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                nextState = Tower_GateReturn;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(LAUNCHER_TIMER);
            break;

        default:
            break;
        }
        break;

    case Tower_GateReturn:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_SetFeederServo(GATE_HOLD_US);
            ES_Timer_InitTimer(LAUNCHER_TIMER, TOWER_GATE_RETURN_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                ES_Event shotEv = {SHOT_FIRED, 1};
                shotsInVolley++;
                PostSluggyHSM(shotEv);

                if (shotsInVolley >= TOWER_SHOTS_PER_VOLLEY) {
                    Sluggy_SetLauncherPower(0);
                    nextState = Tower_LeaveCooldown;
                } else {
                    nextState = Tower_ReloadWait;
                }
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(LAUNCHER_TIMER);
            Sluggy_SetFeederServo(GATE_HOLD_US);
            break;

        default:
            break;
        }
        break;

    case Tower_ReloadWait:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            ES_Timer_InitTimer(LAUNCHER_TIMER, TOWER_RELOAD_WAIT_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                nextState = Tower_GateWiggle;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(LAUNCHER_TIMER);
            break;

        default:
            break;
        }
        break;

    case Tower_LeaveCooldown:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Advance ~18" CW past this tower before re-arming for the next tower
            ApplyGuidedDriveCW(Sluggy_GetCachedTapeMask(), TOWER_LEAVE_SPEED);
            ES_Timer_InitTimer(TOWER_COOLDOWN_TIMER, TOWER_LEAVE_COOLDOWN_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            ApplyGuidedDriveCW((uint8_t)ThisEvent.EventParam, TOWER_LEAVE_SPEED);
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == TOWER_COOLDOWN_TIMER) {
                ES_Event volleyEv = {VOLLEY_COMPLETE, 1};
                Sluggy_StopMotors();
                BannerChecker_ResetTowerLatch();
                PostSluggyHSM(volleyEv);

                nextState = Tower_ReversePreScan;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(TOWER_COOLDOWN_TIMER);
            Sluggy_StopMotors();
            BannerChecker_ResetTowerLatch();
            break;

        default:
            break;
        }
        break;

    default:
        break;
    }

    if (makeTransition == TRUE) {
        RunSubTowerHSM(EXIT_EVENT);
        CurrentState = nextState;
        RunSubTowerHSM(ENTRY_EVENT);
    }

    ES_Tail();
    return ThisEvent;
}
