/****************************************************************************
 * File:   SubOpponentHSM.c
 * Description:
 *   Opponent Engagement Sub-HSM (Left-Facing Coaxial Beacon Z-07, Digital Only):
 *     1. Opp_SpinScan:       360-deg slow CW tank spin searching for 2 kHz beacon.
 *     2. Opp_AdvanceAimCW:   Continues CW briefly from the detected edge and
 *                            checks that Z-07 still sees the beacon.
 *     3. Hybrid Approach (once per volley):
 *        Opp_TurnToApproach (90-deg CCW) -> Opp_DriveCloser (800 ms, stopping
 *        early on front floor tape) -> Opp_BumpBackOff (~6" backup if front
 *        bumper hit) -> Opp_TurnToShoot (CW pre-turn to reacquire the beacon).
 *     4. Opp_SpinUp + Burst: Spins dual flywheels at OPP_SHOOTER_PWM and fires
 *                            3 balls using fast forward push (1400 us) + slow
 *                            backstroke (2000 us, 5 us/10ms) + 1.0 s delay/shot.
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "SluggyHardware.h"
#include "SensorService.h"
#include "SluggyEventCheckers.h"
#include "SluggyHSM.h"
#include "SubOpponentHSM.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define OPP_SCAN_SPEED          62      /* CW spin speed (%) — breaks tank static friction */
#define OPP_TURN_SPEED          68      /* 90-deg approach / return pivot speed (%) */
#define OPP_APPROACH_SPEED      68      /* Hybrid forward drive speed (%) */

#define OPP_SCAN_TIMEOUT_MS     3400    /* Max 360-deg search time before leaving */
#define OPP_CLEAR_LOBE_MAX_MS   650     /* Max CCW back-out if starting inside wide beacon lobe */
#define OPP_AIM_ADVANCE_MS      65      /* Extra CW travel after the debounced leading edge */
#define OPP_TURN_90_MS          310     /* 90-deg CCW pivot to face Front at beacon */
#define OPP_APPROACH_MS         580     /* ~15-20" forward drive toward beacon */
#define OPP_BUMP_BACKOFF_MS     240     /* ~6" backup if front bumper hits opponent */
#define OPP_TURN_BACK_MS        180     /* ~50-55 deg CW pre-turn before re-lock */

#define OPP_SPINUP_MS           650     /* Dual flywheel spin-up time */
#define OPP_GATE_FEED_MS        310     /* Full-speed push (~120 ms) + open dwell */
#define OPP_GATE_RETURN_MS      1350    /* ~1200 ms slow backstroke + margin */
#define OPP_RELOAD_WAIT_MS      400     /* Pause before next 650 ms SpinUp (~1.05 s total) */
#define OPP_ARC_SPEED           60      /* Small left/right aim spread pivot speed (%) */
#define OPP_ARC_LEFT_MS         130      /* Shot 2: small Left (CCW) arc from center */
#define OPP_ARC_RIGHT_MS        130     /* Shot 3: small Right (CW) arc across center */
#define OPP_SHOTS_PER_VOLLEY    3       /* 2 required + 1 spare insurance */

typedef enum {
    InitPSubState,
    Opp_ClearLobeCCW,
    Opp_SpinScan,
    Opp_AdvanceAimCW,
    Opp_TurnToApproach,
    Opp_DriveCloser,
    Opp_BumpBackOff,
    Opp_TurnToShoot,
    Opp_SpinUp,
    Opp_GateFeed,
    Opp_GateReturn,
    Opp_ReloadWait,
} SubOpponentHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Opp_ClearLobeCCW",
	"Opp_SpinScan",
	"Opp_AdvanceAimCW",
	"Opp_TurnToApproach",
	"Opp_DriveCloser",
	"Opp_BumpBackOff",
	"Opp_TurnToShoot",
	"Opp_SpinUp",
	"Opp_GateFeed",
	"Opp_GateReturn",
	"Opp_ReloadWait",
};


/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static SubOpponentHSMState_t CurrentState = InitPSubState;
static uint8_t  shotsInVolley = 0;
static uint32_t aimAdvanceStartMs;
static uint8_t  approachDone  = FALSE;

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitSubOpponentHSM(void)
{
    ES_Event returnEvent;

    shotsInVolley = 0;
    approachDone  = FALSE;
    CurrentState  = InitPSubState;

    returnEvent = RunSubOpponentHSM(INIT_EVENT);
    if (returnEvent.EventType == ES_NO_EVENT) {
        return TRUE;
    }
    return FALSE;
}

ES_Event RunSubOpponentHSM(ES_Event ThisEvent)
{
    uint8_t makeTransition = FALSE;
    SubOpponentHSMState_t nextState = CurrentState;

    ES_Tattle();

    switch (CurrentState) {
    case InitPSubState:
        if (ThisEvent.EventType == ES_INIT) {
            shotsInVolley = 0;
            approachDone  = FALSE;
            nextState = SensorService_GetBeacon() ? Opp_ClearLobeCCW : Opp_SpinScan;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
        }
        break;

    case Opp_ClearLobeCCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Started inside wide beacon lobe: back out CCW past leading edge first
            Sluggy_Drive(-OPP_SCAN_SPEED, OPP_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_CLEAR_LOBE_MAX_MS);
            break;

        case BEACON_LOST:
            nextState = Opp_SpinScan;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    case Opp_SpinScan:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Slow CW tank spin to sweep left-facing coaxial beacon across 360 deg
            Sluggy_Drive(OPP_SCAN_SPEED, -OPP_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_SCAN_TIMEOUT_MS);
            break;

        case BEACON_FOUND:
            nextState = Opp_AdvanceAimCW;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            // Let NAV_TIMER scan timeout bubble up to SluggyHSM to begin perimeter search
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    case Opp_AdvanceAimCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_Drive(OPP_SCAN_SPEED, -OPP_SCAN_SPEED);
            aimAdvanceStartMs = ES_Timer_GetTime();
            ES_Timer_InitTimer(NAV_TIMER, OPP_AIM_ADVANCE_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam != NAV_TIMER) {
                break;
            }
            if (ES_Timer_GetTime() - aimAdvanceStartMs < OPP_AIM_ADVANCE_MS) {
                // A scan or pre-turn timeout may already have been queued at the edge.
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (SensorService_GetBeacon() && Sluggy_ReadBeaconDigitalRaw()) {
                nextState = approachDone ? Opp_SpinUp : Opp_TurnToApproach;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            // If the beacon is gone, pass the timeout up to begin perimeter search.
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    case Opp_TurnToApproach:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Pivot 90 deg CCW so Front faces the left-detected opponent beacon
            Sluggy_Drive(-OPP_TURN_SPEED, OPP_TURN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_TURN_90_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                if ((SensorService_GetBumpers() & BUMP_FRONT_MASK) != 0) {
                    approachDone = TRUE;
                    nextState = Opp_BumpBackOff;
                } else if ((Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK) != 0) {
                    approachDone = TRUE;
                    nextState = Opp_TurnToShoot;
                } else {
                    nextState = Opp_DriveCloser;
                }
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

    case Opp_DriveCloser:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            approachDone = TRUE;
            Sluggy_Drive(OPP_APPROACH_SPEED, OPP_APPROACH_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_APPROACH_MS);
            break;

        case BUMP_PRESSED:
            if ((ThisEvent.EventParam & BUMP_FRONT_MASK) != 0) {
                nextState = Opp_BumpBackOff;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case TAPE_DETECTED:
            if ((ThisEvent.EventParam & TAPE_FRONT_MASK) != 0) {
                Sluggy_StopMotors();
                nextState = Opp_TurnToShoot;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Opp_TurnToShoot;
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

    case Opp_BumpBackOff:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Back off ~6" after front bumper contact to clear opponent cleanly
            Sluggy_Drive(-OPP_APPROACH_SPEED, -OPP_APPROACH_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_BUMP_BACKOFF_MS);
            break;

        case BUMP_PRESSED:
            if (((ThisEvent.EventParam & BUMP_REAR_MASK) != 0) &&
                ((ThisEvent.EventParam & BUMP_FRONT_MASK) == 0)) {
                nextState = Opp_TurnToShoot;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case TAPE_DETECTED:
            if ((ThisEvent.EventParam & TAPE_REAR_MASK) != 0) {
                nextState = Opp_TurnToShoot;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Opp_TurnToShoot;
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

    case Opp_TurnToShoot:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // CW pre-turn (~50-55 deg) so 62% CW sweep re-locks left shooter on beacon
            Sluggy_Drive(OPP_TURN_SPEED, -OPP_TURN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_TURN_BACK_MS);
            break;

        case BEACON_FOUND:
            nextState = Opp_AdvanceAimCW;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = SensorService_GetBeacon() ? Opp_ClearLobeCCW : Opp_SpinScan;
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

    case Opp_SpinUp:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_StopMotors();
            Sluggy_SetLauncherPower(OPP_SHOOTER_PWM);
            ES_Timer_InitTimer(LAUNCHER_TIMER, OPP_SPINUP_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                nextState = Opp_GateFeed;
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

    case Opp_GateFeed:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Open MG90S gate at full speed to calibrated GATE_FEED_US (1400 us)
            Sluggy_SetFeederServo(GATE_FEED_US);
            ES_Timer_InitTimer(LAUNCHER_TIMER, OPP_GATE_FEED_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                nextState = Opp_GateReturn;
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

    case Opp_GateReturn:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_SetLauncherPower(0);
            Sluggy_SetFeederServo(GATE_HOLD_US);
            ES_Timer_InitTimer(LAUNCHER_TIMER, OPP_GATE_RETURN_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                ES_Event shotEv = {SHOT_FIRED, 0};
                shotsInVolley++;
                PostSluggyHSM(shotEv);

                if (shotsInVolley >= OPP_SHOTS_PER_VOLLEY) {
                    ES_Event volleyEv = {VOLLEY_COMPLETE, 0};
                    Sluggy_SetLauncherPower(0);
                    approachDone = FALSE;
                    PostSluggyHSM(volleyEv);
                } else {
                    nextState = Opp_ReloadWait;
                    makeTransition = TRUE;
                }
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

    case Opp_ReloadWait:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            ES_Timer_InitTimer(LAUNCHER_TIMER, OPP_RELOAD_WAIT_MS);
            if (shotsInVolley == 1U) {
                // Small Left (CCW) arc before Shot 2
                Sluggy_Drive(-OPP_ARC_SPEED, OPP_ARC_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, OPP_ARC_LEFT_MS);
            } else if (shotsInVolley == 2U) {
                // Small Right (CW) arc across center before Shot 3
                Sluggy_Drive(OPP_ARC_SPEED, -OPP_ARC_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, OPP_ARC_RIGHT_MS);
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == LAUNCHER_TIMER) {
                Sluggy_StopMotors();
                nextState = Opp_SpinUp;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            ES_Timer_StopTimer(LAUNCHER_TIMER);
            Sluggy_StopMotors();
            break;

        default:
            break;
        }
        break;

    default:
        break;
    }

    if (makeTransition == TRUE) {
        RunSubOpponentHSM(EXIT_EVENT);
        CurrentState = nextState;
        RunSubOpponentHSM(ENTRY_EVENT);
    }

    ES_Tail();
    return ThisEvent;
}
