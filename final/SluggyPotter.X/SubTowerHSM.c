/****************************************************************************
 * File:   SubTowerHSM.c
 * Description:
 *   Single-Sensor (R = V-8) Slime Tower Engagement Sub-HSM:
 *     1. Tower_CrawlFindBanner: Pre-spins flywheels (TOWER_SHOOTER_PWM) and
 *                               crawls CW at 35% holding max left overhang
 *                               until R top banner sensor (V-8) sees the dark
 *                               vertical stripe (BANNER_FOUND).
 *     2. Tower_SpinUp:          Stops motors and settles dual flywheels for
 *                               550 ms before opening the feeder gate.
 *     3. Tower_GateFeed / Return / ReloadWait:
 *                               Fires 2 balls (1400 us fast push 310 ms,
 *                               2000 us slow backstroke 1350 ms, 1.0 s delay).
 *     4. Tower_LeaveCooldown:   Drives CW for 1.4 s (~18") past this tower so
 *                               the next search locks onto a DIFFERENT tower.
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
#define TOWER_CRAWL_SPEED       50      /* Smooth CW crawl along tower face (%) */
#define TOWER_CRAWL_TIMEOUT_MS  1800    /* Safety abort if banner missed */

#define TOWER_SPINUP_MS         550     /* Full dual flywheel spin-up settle (ms) */
#define TOWER_GATE_FEED_MS      310     /* Full-speed forward push (~120 ms) + open dwell */
#define TOWER_GATE_RETURN_MS    1350    /* ~1200 ms slow backstroke + margin */
#define TOWER_RELOAD_WAIT_MS    450     /* Pause before next 550 ms SpinUp (~1.0 s total) */
#define TOWER_SHOTS_PER_VOLLEY  2       /* 1 required + 1 spare insurance */

#define TOWER_LEAVE_SPEED       56      /* Cruise speed leaving scored tower (%) */
#define TOWER_LEAVE_COOLDOWN_MS 1100    /* ~18 in CW travel past 12" tower */
#define TOWER_CROSS_WINDOW_MS   450U    /* Catches skewed 11 -> 10 -> 00 and 11 -> 01 -> 00 */

typedef enum {
    InitPSubState,
    Tower_CrawlFindBanner,
    Tower_SpinUp,
    Tower_GateFeed,
    Tower_GateReturn,
    Tower_ReloadWait,
    Tower_LeaveCooldown,
} SubTowerHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Tower_CrawlFindBanner",
	"Tower_SpinUp",
	"Tower_GateFeed",
	"Tower_GateReturn",
	"Tower_ReloadWait",
	"Tower_LeaveCooldown",
};


/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static SubTowerHSMState_t CurrentState = InitPSubState;
static uint8_t  shotsInVolley     = 0;
static uint8_t  towerFrontOutside = TRUE;
static uint8_t  towerRearOutside  = TRUE;
static uint8_t  towerBothRecent   = FALSE;  /* Front pair saw 11 within TOWER_CROSS_WINDOW_MS */
static uint32_t lastTowerBothMs   = 0;
static uint8_t  leaveFinished     = FALSE;  /* VOLLEY_COMPLETE already posted */
static uint8_t  startAtShot       = FALSE;  /* Corner turn already saw BANNER_FOUND */
static uint8_t  skipCrawlAbort    = FALSE;  /* Ignore the tape sample from mid-turn */

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

/*
 * Keeps CW alignment at maximum left overhang (FL=0, RL=0 outside 2" tape;
 * FR=1, RR=1 riding 2" boundary tape) during slow crawl and cooldown departure.
 *
 * Returns TRUE (and stops the motors) when the front pair crossed a corner or
 * boundary (including skewed 11->10->00 / 11->01->00 crossings or all-white
 * corner walk-off). Caller hands back to SubPerimeterHSM -> Perim_CornerBack.
 */
static uint8_t ApplyGuidedDriveCW(uint8_t tapeMask, int8_t baseSpeed)
{
    uint8_t  fl = (tapeMask & TAPE_FL_MASK) != 0;
    uint8_t  fr = (tapeMask & TAPE_FR_MASK) != 0;
    uint8_t  rl = (tapeMask & TAPE_RL_MASK) != 0;
    uint8_t  rr = (tapeMask & TAPE_RR_MASK) != 0;
    uint32_t nowMs = ES_Timer_GetTime();

    if (towerBothRecent && ((nowMs - lastTowerBothMs) > TOWER_CROSS_WINDOW_MS)) {
        towerBothRecent = FALSE;
    }

    if (!rl && rr) {
        towerRearOutside = TRUE;
    } else if (rl && !rr) {
        towerRearOutside = FALSE;
    }

    if ((!fl && !fr && towerBothRecent) ||
        (!fl && !fr && towerFrontOutside && !rl && !rr)) {
        Sluggy_StopMotors();
        towerBothRecent   = FALSE;
        towerFrontOutside = TRUE;
        return TRUE;
    }

    if (!fl && fr) {
        // TARGET max overhang: FL=0 outside tape, FR=1 riding 2" boundary tape
        towerFrontOutside = TRUE;
        if (!rl && rr) {
            Sluggy_Drive((int8_t)(baseSpeed + 1), (int8_t)(baseSpeed - 2));
        } else if (rl) {
            Sluggy_Drive((int8_t)(baseSpeed + 4), (baseSpeed > 14) ? (int8_t)(baseSpeed - 14) : 0);
        } else {
            if (towerRearOutside) {
                Sluggy_Drive((int8_t)(baseSpeed - 6), (int8_t)(baseSpeed + 2));
            } else {
                Sluggy_Drive((int8_t)(baseSpeed + 4), (baseSpeed > 18) ? (int8_t)(baseSpeed - 18) : 0);
            }
        }
    } else if (fl && !fr) {
        // Drifted inward OR crossing skewed 11 -> 10 -> 00
        if (towerBothRecent) {
            Sluggy_Drive(40, 40);
        } else {
            towerFrontOutside = FALSE;
            if (!rl && !rr && !towerRearOutside) {
                Sluggy_Drive((int8_t)(baseSpeed + 2), (baseSpeed > 16) ? (int8_t)(baseSpeed - 16) : 0);
            } else {
                Sluggy_Drive((int8_t)(baseSpeed - 7), (int8_t)(baseSpeed + 4));
            }
        }
    } else if (fl && fr) {
        // Both front on tape: inward drift OR corner tape ahead.
        towerBothRecent = TRUE;
        lastTowerBothMs = nowMs;
        Sluggy_Drive((int8_t)(baseSpeed - 6), (int8_t)(baseSpeed + 1));
    } else {
        if (towerFrontOutside) {
            // Stepped past outer edge with rear still on wall -> smooth tight CW pull-in
            Sluggy_Drive(56, 16);
        } else {
            // Inside white arena -> steer left back toward tape
            Sluggy_Drive((int8_t)(baseSpeed - 7), (int8_t)(baseSpeed + 4));
        }
    }
    return FALSE;
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t SubTower_IsFrontOutside(void)
{
    return towerFrontOutside;
}

void SubTower_NotifyFromCorner(uint8_t fireNow)
{
    startAtShot    = (fireNow != 0);
    skipCrawlAbort = (fireNow == 0);
}

uint8_t InitSubTowerHSM(void)
{
    ES_Event returnEvent;
    uint8_t  initMask = Sluggy_GetCachedTapeMask();

    shotsInVolley     = 0;
    towerFrontOutside = ((initMask & TAPE_FL_MASK) == 0);
    towerRearOutside  = ((initMask & TAPE_RL_MASK) == 0) && ((initMask & TAPE_RR_MASK) != 0);
    towerBothRecent   = FALSE;
    lastTowerBothMs   = 0;
    leaveFinished     = FALSE;
    CurrentState      = InitPSubState;
    returnEvent       = RunSubTowerHSM(INIT_EVENT);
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
            uint8_t initMask  = Sluggy_GetCachedTapeMask();
            shotsInVolley     = 0;
            towerFrontOutside = ((initMask & TAPE_FL_MASK) == 0);
            towerRearOutside  = ((initMask & TAPE_RL_MASK) == 0) && ((initMask & TAPE_RR_MASK) != 0);
            nextState         = startAtShot ? Tower_SpinUp : Tower_CrawlFindBanner;
            startAtShot       = FALSE;
            makeTransition    = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
        }
        break;

    case Tower_CrawlFindBanner:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Keep flywheels OFF while driving to conserve pack voltage, hold max overhang
            Sluggy_SetLauncherPower(0);
            BannerChecker_EnableEdgeScanMode(TRUE);
            towerBothRecent = FALSE;
            lastTowerBothMs = 0;
            if (skipCrawlAbort) {
                // Tape mask is from the corner pivot. Drive forward and let the
                // next tape event decide if the wall was actually lost.
                skipCrawlAbort = FALSE;
                Sluggy_Drive(TOWER_CRAWL_SPEED, TOWER_CRAWL_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, TOWER_CRAWL_TIMEOUT_MS);
                break;
            }
            if (ApplyGuidedDriveCW(Sluggy_GetCachedTapeMask(), TOWER_CRAWL_SPEED)) {
                ES_Event abortEv = {ES_TIMEOUT, NAV_TIMER};
                BannerChecker_ResetTowerLatch();
                PostSluggyHSM(abortEv);
                break;
            }
            ES_Timer_InitTimer(NAV_TIMER, TOWER_CRAWL_TIMEOUT_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (ApplyGuidedDriveCW((uint8_t)ThisEvent.EventParam, TOWER_CRAWL_SPEED)) {
                // Crossed a tape line (corner) mid-crawl: abort this tower the same
                // way a crawl timeout does, so SluggyHSM returns to PerimeterSearch
                // (which backs up and turns CW).
                ES_Timer_StopTimer(NAV_TIMER);
                BannerChecker_ResetTowerLatch();
                ThisEvent.EventType  = ES_TIMEOUT;
                ThisEvent.EventParam = NAV_TIMER;
                break;
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case BANNER_FOUND:
            Sluggy_StopMotors();
            nextState = Tower_SpinUp;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                Sluggy_SetLauncherPower(0);
                BannerChecker_ResetTowerLatch();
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
            ES_Timer_InitTimer(LAUNCHER_TIMER, TOWER_SPINUP_MS);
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
            // Open MG90S gate at full speed to calibrated GATE_FEED_US (1400 us)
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
            Sluggy_SetLauncherPower(0);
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
                nextState = Tower_SpinUp;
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
            leaveFinished   = FALSE;
            towerBothRecent = FALSE;
            lastTowerBothMs = 0;
            if (ApplyGuidedDriveCW(Sluggy_GetCachedTapeMask(), TOWER_LEAVE_SPEED)) {
                ES_Event volleyEv = {VOLLEY_COMPLETE, 1};
                leaveFinished = TRUE;
                PostSluggyHSM(volleyEv);
                break;
            }
            ES_Timer_InitTimer(TOWER_COOLDOWN_TIMER, TOWER_LEAVE_COOLDOWN_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (!leaveFinished &&
                ApplyGuidedDriveCW((uint8_t)ThisEvent.EventParam, TOWER_LEAVE_SPEED)) {
                // Reached a corner before the cooldown ended: stop here and finish
                // the volley now so the perimeter follower handles the corner.
                ES_Event volleyEv = {VOLLEY_COMPLETE, 1};
                ES_Timer_StopTimer(TOWER_COOLDOWN_TIMER);
                leaveFinished = TRUE;
                PostSluggyHSM(volleyEv);
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if ((ThisEvent.EventParam == TOWER_COOLDOWN_TIMER) && !leaveFinished) {
                ES_Event volleyEv = {VOLLEY_COMPLETE, 1};
                leaveFinished = TRUE;
                Sluggy_StopMotors();
                BannerChecker_ResetTowerLatch();
                PostSluggyHSM(volleyEv);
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
