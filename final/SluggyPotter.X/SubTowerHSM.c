/****************************************************************************
 * File:   SubTowerHSM.c
 * Description:
 *   Dual-Sensor Slime Tower Engagement & Closed-Loop Centering Sub-HSM:
 *     1. Tower_ReversePreScan:    Backs up ~4.5" along boundary so Hole #1
 *                                 is guaranteed ahead of V-4/V-8, resets latch.
 *     2. Tower_CrawlFindRim:      Pre-spins flywheels (TOWER_SHOOTER_PWM) and
 *                                 creeps CW at 24% until V-4/V-8 sees bright rim.
 *     3. Tower_CrawlFindBanner:   Creeps CW at 22% across tower body until a
 *                                 top sensor enters the dark vertical banner.
 *     4. Tower_CenterDualSensor:  Closed-loop centering using V-4 (Left/Lead)
 *                                 + V-8 (Right/Trail) straddling shooter:
 *                                   - 0x03 (both dark) -> locked center -> fire!
 *                                   - Lead only        -> creep forward CW
 *                                   - Trail only       -> reverse CW back to 0x03
 *                                     (or narrow-stripe midpoint reverse if
 *                                      a narrow gap Lead -> 0x00 -> Trail occurred)
 *     5. Tower_SpinUp + Burst:    Settles flywheels and fires 2 balls using the
 *                                 45-deg clamped MG90S gate (Y-07).
 *     6. Tower_LeaveCooldown:     Drives CW for 1.4 s (~18") past this tower so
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
#define TOWER_CRAWL_BANNER_SPD  22      /* Slower CW crawl to find dark banner */
#define TOWER_CRAWL_TIMEOUT_MS  2500    /* Safety abort if rim/banner missed */

#define TOWER_CENTER_SPEED      18      /* Closed-loop dual-sensor creep speed (%) */
#define TOWER_CENTER_TIMEOUT_MS 2200    /* Safety timeout on dual-sensor centering */
#define TOWER_NARROW_GAP_MAX_MS 450     /* Max Lead->0->Trail gap for midpoint rev */
#define TOWER_REACQUIRE_LAG_MS  35      /* Reversal backlash/hysteresis compensation (ms) */
#define TOWER_BOTH_SETTLE_MS    30      /* Settle delay when entering already 0x03 */

#define TOWER_SETTLE_SPIN_MS    300     /* Extra flywheel settle (already spun up) */
#define TOWER_GATE_WIGGLE_MS    60      /* 5-deg micro-twitch inside 45-deg span */
#define TOWER_GATE_FEED_MS      300     /* 45-deg open hold time */
#define TOWER_GATE_RETURN_MS    250     /* Close gate to 1500 us */
#define TOWER_RELOAD_WAIT_MS    200     /* Pause between burst balls */
#define TOWER_SHOTS_PER_VOLLEY  2       /* 1 required + 1 spare insurance */

#define TOWER_LEAVE_SPEED       50      /* Cruise speed leaving scored tower (%) */
#define TOWER_LEAVE_COOLDOWN_MS 1400    /* ~18 in CW travel past 12" tower */

#if BANNER_SWAP_LR
#define BANNER_LEAD_MASK        BANNER_RIGHT_MASK
#define BANNER_TRAIL_MASK       BANNER_LEFT_MASK
#else
#define BANNER_LEAD_MASK        BANNER_LEFT_MASK
#define BANNER_TRAIL_MASK       BANNER_RIGHT_MASK
#endif

typedef enum {
    InitPSubState,
    Tower_ReversePreScan,
    Tower_CrawlFindRim,
    Tower_CrawlFindBanner,
    Tower_CenterDualSensor,
    Tower_NarrowMidpointRev,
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
	"Tower_CenterDualSensor",
	"Tower_NarrowMidpointRev",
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
static uint8_t  shotsInVolley  = 0;
static uint8_t  lastBannerMask = 0x00;
static uint8_t  sawLeadThenGap = FALSE;
static uint8_t  everSawBanner  = FALSE;
static uint32_t tGapStartMs    = 0;
static uint16_t narrowRevMs    = 120;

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
 * slowly during dual-sensor centering or narrow-stripe midpoint reverse.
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

/*
 * Closed-loop steering law for Tower_CenterDualSensor.
 * Returns the next state (Tower_SpinUp, Tower_NarrowMidpointRev, or CurrentState).
 */
static SubTowerHSMState_t DriveForDualBannerMask(uint8_t mask, uint8_t tapeMask, uint8_t fromEntry)
{
    if (mask != 0) {
        everSawBanner = TRUE;
    }

    if (mask == BANNER_BOTH_MASK) {
        Sluggy_StopMotors();
        lastBannerMask = mask;
        if (!fromEntry) {
            return Tower_SpinUp;
        }
        return CurrentState;
    }

    if (mask == BANNER_LEAD_MASK) {
        sawLeadThenGap = FALSE;
        ApplyGuidedDriveCW(tapeMask, TOWER_CENTER_SPEED);
    } else if (mask == BANNER_TRAIL_MASK) {
        if (sawLeadThenGap) {
            uint32_t gapMs = ES_Timer_GetTime() - tGapStartMs;
            if (gapMs <= TOWER_NARROW_GAP_MAX_MS) {
                int32_t revMs = (int32_t)(gapMs / 2U) +
                                (int32_t)TOWER_REACQUIRE_LAG_MS +
                                (int32_t)BANNER_CENTER_TRIM_MS;
                if (revMs < 30) {
                    revMs = 30;
                } else if (revMs > 300) {
                    revMs = 300;
                }
                narrowRevMs    = (uint16_t)revMs;
                lastBannerMask = mask;
                Sluggy_StopMotors();
                if (!fromEntry) {
                    return Tower_NarrowMidpointRev;
                }
                return CurrentState;
            }
            sawLeadThenGap = FALSE;
        }
        // Overshot a wide banner onto trailing sensor -> reverse CW back toward 0x03
        ApplyGuidedReverseCW(tapeMask, TOWER_CENTER_SPEED);
    } else {
        // mask == 0x00: crossed off leading edge (record narrow-stripe gap start) or seeking
        if ((mask != lastBannerMask) && (lastBannerMask == BANNER_LEAD_MASK)) {
            sawLeadThenGap = TRUE;
            tGapStartMs    = ES_Timer_GetTime();
        }
        ApplyGuidedDriveCW(tapeMask, TOWER_CENTER_SPEED);
    }

    lastBannerMask = mask;
    return CurrentState;
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitSubTowerHSM(void)
{
    ES_Event returnEvent;

    shotsInVolley  = 0;
    lastBannerMask = 0x00;
    sawLeadThenGap = FALSE;
    everSawBanner  = FALSE;
    tGapStartMs    = 0;
    narrowRevMs    = 120;
    CurrentState   = InitPSubState;
    returnEvent    = RunSubTowerHSM(INIT_EVENT);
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
            shotsInVolley  = 0;
            lastBannerMask = 0x00;
            sawLeadThenGap = FALSE;
            everSawBanner  = FALSE;
            tGapStartMs    = 0;
            narrowRevMs    = 120;
            if (Sluggy_GetCachedBannerMask() != 0) {
                BannerChecker_EnableEdgeScanMode(TRUE);
                Sluggy_SetLauncherPower(TOWER_SHOOTER_PWM);
                nextState = Tower_CenterDualSensor;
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
            nextState = Tower_CenterDualSensor;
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
            // First banner edge seen -> enter closed-loop dual-sensor centering
            nextState = Tower_CenterDualSensor;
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

    case Tower_CenterDualSensor:
        switch (ThisEvent.EventType) {
        case ES_ENTRY: {
            uint8_t mask;
            Sluggy_SetLauncherPower(TOWER_SHOOTER_PWM);
            BannerChecker_EnableEdgeScanMode(TRUE);
            mask = Sluggy_GetCachedBannerMask();
            lastBannerMask = mask;
            sawLeadThenGap = FALSE;
            everSawBanner  = (mask != 0);
            DriveForDualBannerMask(mask, Sluggy_GetCachedTapeMask(), TRUE);
            ES_Timer_InitTimer(NAV_TIMER,
                               (mask == BANNER_BOTH_MASK) ? TOWER_BOTH_SETTLE_MS : TOWER_CENTER_TIMEOUT_MS);
            break;
        }

        case BANNER_FOUND:
        case BANNER_LOST: {
            SubTowerHSMState_t target = DriveForDualBannerMask(
                (uint8_t)ThisEvent.EventParam, Sluggy_GetCachedTapeMask(), FALSE);
            if (target != CurrentState) {
                nextState = target;
                makeTransition = TRUE;
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            SubTowerHSMState_t target = DriveForDualBannerMask(
                Sluggy_GetCachedBannerMask(), (uint8_t)ThisEvent.EventParam, FALSE);
            if (target != CurrentState) {
                nextState = target;
                makeTransition = TRUE;
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                if (everSawBanner) {
                    nextState = Tower_SpinUp;
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
                } else {
                    // Timed out without seeing either banner -> bubble to SluggyHSM
                    Sluggy_SetLauncherPower(0);
                }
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

    case Tower_NarrowMidpointRev:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            ApplyGuidedReverseCW(Sluggy_GetCachedTapeMask(), TOWER_CENTER_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, narrowRevMs);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            ApplyGuidedReverseCW((uint8_t)ThisEvent.EventParam, TOWER_CENTER_SPEED);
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
