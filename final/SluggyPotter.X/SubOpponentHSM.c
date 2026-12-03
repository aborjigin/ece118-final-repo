/****************************************************************************
 * File:   SubOpponentHSM.c
 * Description:
 *   Opponent Engagement Sub-HSM (Left-Facing Coaxial Beacon Z-07, Digital Only):
 *     1. Opp_SpinScan:       360-deg slow CW tank spin searching for 2 kHz beacon.
 *     2. Opp_MeasureLobe:    Keeps spinning CW while Z-07 is active (recording
 *                            tLobeStartMs) until BEACON_LOST or max lobe cap.
 *     3. Opp_CenterReverse:  Reverses CCW to aim at the digital beacon lobe midpoint.
 *     4. Hybrid Approach (once per volley):
 *        Opp_TurnToApproach (90-deg CCW) -> Opp_DriveCloser (800 ms, stopping
 *        early on front floor tape) -> Opp_BumpBackOff (~6" backup if front
 *        bumper hit) -> Opp_TurnToShoot (CW pre-turn back into SpinScan/MeasureLobe).
 *     5. Opp_SpinUp + Burst: Spins dual flywheels at OPP_SHOOTER_PWM and fires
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
#define OPP_SCAN_SPEED          32      /* Slow CW spin speed (%) */
#define OPP_TURN_SPEED          55      /* 90-deg approach / return pivot speed (%) */
#define OPP_APPROACH_SPEED      55      /* Hybrid forward drive speed (%) */

#define OPP_SCAN_TIMEOUT_MS     4500    /* Max 360-deg search time before leaving */
#define OPP_MAX_LOBE_MS         600     /* Safety cap on Opp_MeasureLobe duration */
#define OPP_BRAKE_TRIM_MS       35      /* Backlash/inertia trim on reversal */
#define OPP_TURN_90_MS          420     /* 90-deg CCW pivot to face Front at beacon */
#define OPP_APPROACH_MS         800     /* ~15-20" forward drive toward beacon */
#define OPP_BUMP_BACKOFF_MS     320     /* ~6" backup if front bumper hits opponent */
#define OPP_TURN_BACK_MS        240     /* ~50-55 deg CW pre-turn before re-lock */

#define OPP_SPINUP_MS           650     /* Dual flywheel spin-up time */
#define OPP_GATE_FEED_MS        310     /* Full-speed push (~120 ms) + open dwell */
#define OPP_GATE_RETURN_MS      1350    /* ~1200 ms slow backstroke + margin */
#define OPP_RELOAD_WAIT_MS      1000    /* 1.0 s delay between shots */
#define OPP_SHOTS_PER_VOLLEY    3       /* 2 required + 1 spare insurance */

typedef enum {
    InitPSubState,
    Opp_SpinScan,
    Opp_MeasureLobe,
    Opp_CenterReverse,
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
	"Opp_SpinScan",
	"Opp_MeasureLobe",
	"Opp_CenterReverse",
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
static uint32_t tLobeStartMs  = 0;
static uint8_t  approachDone  = FALSE;

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitSubOpponentHSM(void)
{
    ES_Event returnEvent;

    shotsInVolley = 0;
    tLobeStartMs  = 0;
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
            tLobeStartMs  = 0;
            approachDone  = FALSE;
            nextState = SensorService_GetBeacon() ? Opp_MeasureLobe : Opp_SpinScan;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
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
            nextState = Opp_MeasureLobe;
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

    case Opp_MeasureLobe:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            tLobeStartMs = ES_Timer_GetTime();
            Sluggy_Drive(OPP_SCAN_SPEED, -OPP_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_MAX_LOBE_MS);
            break;

        case BEACON_LOST:
            nextState = Opp_CenterReverse;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Opp_CenterReverse;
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

    case Opp_CenterReverse:
        switch (ThisEvent.EventType) {
        case ES_ENTRY: {
            uint32_t lobeMs = ES_Timer_GetTime() - tLobeStartMs;
            uint32_t backMs = (lobeMs / 2U) + OPP_BRAKE_TRIM_MS;
            if (backMs < 30U) {
                backMs = 30U;
            } else if (backMs > 400U) {
                backMs = 400U;
            }
            // Reverse CCW back onto the digital Z-07 lobe midpoint
            Sluggy_Drive(-OPP_SCAN_SPEED, OPP_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, backMs);
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                nextState = (!approachDone) ? Opp_TurnToApproach : Opp_SpinUp;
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
            // CW pre-turn (~50-55 deg) so slow 32% CW sweep re-locks left shooter on beacon
            Sluggy_Drive(OPP_TURN_SPEED, -OPP_TURN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_TURN_BACK_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = SensorService_GetBeacon() ? Opp_MeasureLobe : Opp_SpinScan;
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
                    nextState = Opp_SpinScan;
                } else {
                    nextState = Opp_ReloadWait;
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

    case Opp_ReloadWait:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            ES_Timer_InitTimer(LAUNCHER_TIMER, OPP_RELOAD_WAIT_MS);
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
