/****************************************************************************
 * File:   SubTowerHSM.c
 * Description:
 *   Single-Sensor (V-4) Slime Tower Engagement Sub-HSM:
 *     1. Tower_CrawlFindBanner: Pre-spins flywheels (TOWER_SHOOTER_PWM) and
 *                               crawls CW at 35% holding max left overhang
 *                               until the left banner sensor sees the dark
 *                               vertical stripe (BANNER_FOUND).
 *     2. Tower_Backup:          After the stripe is confirmed, reverse for 75 ms
 *                               to undo the travel during that confirmation.
 *     3. Tower_SpinUp:          Stops motors and settles dual flywheels for
 *                               550 ms before opening the feeder gate.
 *     4. Tower_GateFeed / Return / ReloadWait:
 *                               Fires 2 balls (1400 us fast push 310 ms,
 *                               2000 us slow backstroke 1350 ms, 1.0 s delay).
 *     5. Tower_LeaveCooldown:   Drives CW along the tape past this tower so
 *                               the next search does not reshoot it immediately.
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SluggyHSM.h"
#include "SubTowerHSM.h"
#include "SubPerimeterHSM.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define TOWER_CRAWL_SPEED       60      /* Smooth CW crawl along tower face (%) */
#define TOWER_CRAWL_TIMEOUT_MS  1800    /* Safety abort if banner missed */
#define TOWER_BACKUP_MS         75      /* Reverse after the stripe to undo the overshoot */
#define TOWER_BACKUP_SPEED      70      /* Follow speed during that reverse */

#define TOWER_SPINUP_MS         550     /* Full dual flywheel spin-up settle (ms) */
#define TOWER_GATE_FEED_MS      310     /* Full-speed forward push (~120 ms) + open dwell */
#define TOWER_GATE_RETURN_MS    1350    /* ~1200 ms slow backstroke + margin */
#define TOWER_RELOAD_WAIT_MS    450     /* Pause before next 550 ms SpinUp (~1.0 s total) */
#define TOWER_SHOTS_PER_VOLLEY  2       /* 1 required + 1 spare insurance */

#define TOWER_LEAVE_SPEED       66      /* Cruise speed leaving scored tower (%) */
#define TOWER_LEAVE_COOLDOWN_MS 950     /* Travel past this tower before the next search */

typedef enum {
    InitPSubState,
    Tower_CrawlFindBanner,
    Tower_Backup,
    Tower_SpinUp,
    Tower_GateFeed,
    Tower_GateReturn,
    Tower_ReloadWait,
    Tower_LeaveCooldown,
} SubTowerHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Tower_CrawlFindBanner",
	"Tower_Backup",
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
static uint8_t  leaveFinished     = FALSE;  /* VOLLEY_COMPLETE already posted */

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

/* Return to perimeter recovery if the tower crawl loses the line. */
static uint8_t ApplyGuidedDriveCW(uint8_t mask, int8_t speed)
{
    towerFrontOutside = (mask & TAPE_FL_MASK) == 0;
    if (!(mask & TAPE_FRONT_MASK)) {
        Sluggy_StopMotors();
        return TRUE;
    }
    return SubPerimeter_Steer(mask, speed);
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t SubTower_IsFrontOutside(void)
{
    return towerFrontOutside;
}

uint8_t InitSubTowerHSM(void)
{
    ES_Event returnEvent;
    uint8_t  initMask = Sluggy_GetCachedTapeMask();

    shotsInVolley     = 0;
    towerFrontOutside = ((initMask & TAPE_FL_MASK) == 0);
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
            // The perimeter may already have received the stripe event.
            nextState = Sluggy_GetCachedBannerMask() ? Tower_Backup : Tower_CrawlFindBanner;
            makeTransition    = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
        }
        break;

    case Tower_CrawlFindBanner:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Keep flywheels OFF while driving to conserve pack voltage, hold max overhang
            Sluggy_SetLauncherPower(0);
#if HAS_TRACK_WIRE
            // Track-wire entry may precede optical tower-face detection.
            BannerChecker_EnableEdgeScanMode(TRUE);
#endif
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
            nextState = Tower_Backup;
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

    case Tower_Backup:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_SetLauncherPower(0);
            Sluggy_Drive(-TOWER_BACKUP_SPEED, -TOWER_BACKUP_SPEED);
            ES_Timer_InitTimer(LAUNCHER_TIMER, TOWER_BACKUP_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                // A crawl timeout may already have been queued when the stripe was found.
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                Sluggy_StopMotors();
                nextState = Tower_SpinUp;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(LAUNCHER_TIMER);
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
            leaveFinished = FALSE;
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
