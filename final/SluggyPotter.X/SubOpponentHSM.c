/****************************************************************************
 * File:   SubOpponentHSM.c
 * Description:
 *   Opponent Engagement Sub-HSM (Left-Facing Coaxial Beacon Z-07 + V-4 ADC):
 *     1. Opp_SpinScan:       360-deg slow CW tank spin searching for 2 kHz beacon.
 *     2. Opp_TrackPeak:      Samples V-4 ADC every 10 ms across the beacon lobe
 *                            to record peakAdc & tPeak until BEACON_LOST.
 *     3. Opp_CenterReverse:  Reverses CCW for (now - tPeak + brake) to lock
 *                            dead-on the IR peak.
 *     4. Distance Guard:     If peakAdc < BEACON_SHOOTABLE_ADC (>4.5 ft),
 *                            pivots 90 deg CCW -> drives closer -> pivots 90 deg CW.
 *     5. Opp_SpinUp + Burst: Spins dual flywheels at range-compensated PWM and
 *                            fires 3 balls using the 45-deg-clamped MG90S gate.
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
#define OPP_TURN_90_SPEED       50      /* 90-deg turn speed for close-the-gap (%) */
#define OPP_APPROACH_SPEED      55      /* Forward approach speed (%) */

#define OPP_SCAN_TIMEOUT_MS     4500    /* Max 360-deg search time before leaving */
#define OPP_MAX_LOBE_MS         450     /* Safety cap on Opp_TrackPeak duration */
#define OPP_BRAKE_TRIM_MS       35      /* Backlash/inertia trim on reversal */
#define OPP_TURN_90_MS          420     /* ~90 deg turn duration (calibrate!) */
#define OPP_APPROACH_MS         850     /* ~20 in forward close-the-gap duration */
#define OPP_SAMPLE_PERIOD_MS    10      /* V-4 peak polling rate */

#define OPP_SPINUP_MS           650     /* Dual flywheel spin-up time */
#define OPP_GATE_WIGGLE_MS      60      /* Micro-twitch inside 45-deg safe span */
#define OPP_GATE_FEED_MS        300     /* Hold 45 deg open to drop 1 ball */
#define OPP_GATE_RETURN_MS      250     /* Return gate to 1500 us closed */
#define OPP_RELOAD_WAIT_MS      200     /* Pause for serpentine chute refill */
#define OPP_SHOTS_PER_VOLLEY    3       /* 2 required + 1 spare insurance */

typedef enum {
    InitPSubState,
    Opp_SpinScan,
    Opp_TrackPeak,
    Opp_CenterReverse,
    Opp_TurnToApproach,
    Opp_DriveCloser,
    Opp_TurnBackLeft,
    Opp_SpinUp,
    Opp_GateWiggle,
    Opp_GateFeed,
    Opp_GateReturn,
    Opp_ReloadWait,
} SubOpponentHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Opp_SpinScan",
	"Opp_TrackPeak",
	"Opp_CenterReverse",
	"Opp_TurnToApproach",
	"Opp_DriveCloser",
	"Opp_TurnBackLeft",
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
static uint8_t  shotsInVolley  = 0;
static uint8_t  approachedOnce = FALSE;
static uint16_t peakAdc        = 0;
static uint32_t tPeakMs        = 0;

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitSubOpponentHSM(void)
{
    ES_Event returnEvent;

    shotsInVolley  = 0;
    approachedOnce = FALSE;
    peakAdc        = 0;
    tPeakMs        = 0;
    CurrentState   = InitPSubState;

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
            shotsInVolley  = 0;
            approachedOnce = FALSE;
            peakAdc        = 0;
            nextState = SensorService_GetBeacon() ? Opp_TrackPeak : Opp_SpinScan;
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
            nextState = Opp_TrackPeak;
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

    case Opp_TrackPeak:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            peakAdc = Sluggy_ReadBeaconADC();
            tPeakMs = ES_Timer_GetTime();
            Sluggy_Drive(OPP_SCAN_SPEED, -OPP_SCAN_SPEED);
            ES_Timer_InitTimer(BEACON_SAMPLE_TIMER, OPP_SAMPLE_PERIOD_MS);
            ES_Timer_InitTimer(NAV_TIMER, OPP_MAX_LOBE_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == BEACON_SAMPLE_TIMER) {
                uint16_t curAdc = Sluggy_ReadBeaconADC();
                if (curAdc >= peakAdc) {
                    peakAdc = curAdc;
                    tPeakMs = ES_Timer_GetTime();
                }
                ES_Timer_InitTimer(BEACON_SAMPLE_TIMER, OPP_SAMPLE_PERIOD_MS);
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Opp_CenterReverse;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case BEACON_LOST:
            nextState = Opp_CenterReverse;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(BEACON_SAMPLE_TIMER);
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
            uint32_t elapsed = ES_Timer_GetTime() - tPeakMs;
            uint32_t backMs  = elapsed + OPP_BRAKE_TRIM_MS;
            if (backMs < 30U) {
                backMs = 30U;
            } else if (backMs > 350U) {
                backMs = 350U;
            }
            // Reverse CCW back onto the recorded V-4 analog peak
            Sluggy_Drive(-OPP_SCAN_SPEED, OPP_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, backMs);
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
                if ((peakAdc < BEACON_SHOOTABLE_ADC) && !approachedOnce) {
                    // Opponent is too far (>4.5 ft) -> turn 90 deg CCW & close the gap
                    approachedOnce = TRUE;
                    nextState = Opp_TurnToApproach;
                } else {
                    nextState = Opp_SpinUp;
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

    case Opp_TurnToApproach:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Pivot 90 deg CCW so FRONT points toward the left-aimed opponent
            Sluggy_Drive(-OPP_TURN_90_SPEED, OPP_TURN_90_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_TURN_90_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Opp_DriveCloser;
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
            Sluggy_Drive(OPP_APPROACH_SPEED, OPP_APPROACH_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_APPROACH_MS);
            break;

        case TAPE_DETECTED:
            if ((ThisEvent.EventParam & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                // Stop before crossing boundary tape and turn shooter back toward opponent
                nextState = Opp_TurnBackLeft;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Opp_TurnBackLeft;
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

    case Opp_TurnBackLeft:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Pivot 90 deg CW so left shooter points at opponent again
            Sluggy_Drive(OPP_TURN_90_SPEED, -OPP_TURN_90_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_TURN_90_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = SensorService_GetBeacon() ? Opp_TrackPeak : Opp_SpinScan;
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
            Sluggy_SetLauncherPower(Sluggy_ComputeOpponentShooterPwm(peakAdc));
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
