/****************************************************************************
 * File:   SubOpponentHSM.c
 * Description:
 *   Opponent Engagement Sub-HSM (Z-07 digital beacon on the left, aimed along the shooter):
 *     1. Opp_SpinScan:       360-deg slow CW tank spin searching for 2 kHz beacon.
 *     2. Opp_MeasureLobe:    Keeps spinning CW while Z-07 is active (recording
 *                            tLobeStartMs) until BEACON_LOST or max lobe cap.
 *     3. Opp_CenterReverse:  Reverses CCW for (lobeMs / 2) + OPP_BRAKE_TRIM_MS
 *                            to aim at the digital beacon lobe midpoint.
 *     4. Opp_SpinUp + Burst: Spins dual flywheels at fixed OPP_SHOOTER_PWM and
 *                            fires 2 balls using the 45-deg-clamped MG90S gate.
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "SluggyHardware.h"
#include "SensorService.h"
#include "SluggyHSM.h"
#include "SubOpponentHSM.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define OPP_SCAN_SPEED          32      /* Slow CW spin speed (%) */

#define OPP_SCAN_TIMEOUT_MS     4500    /* Max 360-deg search time before leaving */
#define OPP_MAX_LOBE_MS         450     /* Safety cap on Opp_MeasureLobe duration */
#define OPP_BRAKE_TRIM_MS       35      /* Backlash/inertia trim on reversal */

#define OPP_SPINUP_MS           650     /* Dual flywheel spin-up time */
#define OPP_GATE_WIGGLE_MS      60      /* Micro-twitch inside 45-deg safe span */
#define OPP_GATE_FEED_MS        300     /* Hold 45 deg open to drop 1 ball */
#define OPP_GATE_RETURN_MS      250     /* Return gate to 1500 us closed */
#define OPP_RELOAD_WAIT_MS      200     /* Pause for serpentine chute refill */
#define OPP_SHOTS_PER_VOLLEY    2       /* One 2-ball burst per opponent visit */

typedef enum {
    InitPSubState,
    Opp_SpinScan,
    Opp_MeasureLobe,
    Opp_CenterReverse,
    Opp_SpinUp,
    Opp_GateWiggle,
    Opp_GateFeed,
    Opp_GateReturn,
    Opp_ReloadWait,
} SubOpponentHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Opp_SpinScan",
	"Opp_MeasureLobe",
	"Opp_CenterReverse",
	"Opp_SpinUp",
	"Opp_GateWiggle",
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

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitSubOpponentHSM(void)
{
    ES_Event returnEvent;

    shotsInVolley = 0;
    tLobeStartMs  = 0;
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
            } else if (backMs > 350U) {
                backMs = 350U;
            }
            // Reverse CCW back onto the digital Z-07 lobe midpoint
            Sluggy_Drive(-OPP_SCAN_SPEED, OPP_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, backMs);
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                nextState = Opp_SpinUp;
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
                nextState = Opp_GateWiggle;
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

    case Opp_GateWiggle:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Slight 5-deg micro-twitch inside 45-deg safe range prevents ball bridging
            Sluggy_SetFeederServo(GATE_WIGGLE_US);
            ES_Timer_InitTimer(LAUNCHER_TIMER, OPP_GATE_WIGGLE_MS);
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
            // Rotate MG90S exactly 45 deg open (hard-clamped at 1950 us)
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
                nextState = Opp_GateWiggle;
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
