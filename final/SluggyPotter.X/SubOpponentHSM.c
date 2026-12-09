/****************************************************************************
 * File:   SubOpponentHSM.c
 * Description:
 *   Opponent Engagement Sub-HSM (Left-Facing Coaxial Beacon Z-07, Digital Only):
 *     1. Opp_SpinScan:       360-deg slow CW tank spin searching for 2 kHz beacon.
 *     2. Opp_AdvanceAimCW:   Continues CW for 390 ms from the detected edge
 *                            so the wide lobe is centered, then checks Z-07.
 *     3. Opp_SpinUp + Burst: Stops in place, spins the flywheels for 1.65 s,
 *                            then fires 3 balls. No drive toward the opponent.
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
#define OPP_SCAN_SPEED          70      /* CW spin speed (%) — breaks tank static friction */

#define OPP_SCAN_TIMEOUT_MS     5000    /* Max search spin before leaving for the perimeter */
#define OPP_CLEAR_LOBE_MAX_MS   1100    /* Max CW back-out if starting inside wide beacon lobe */
#define OPP_AIM_ADVANCE_MS      425     /* Extra CW after the leading edge to center the wide lobe */

#define OPP_SPINUP_MS           1650    /* 650 ms settle plus 1 s before the gate opens */
#define OPP_GATE_FEED_MS        310     /* Full-speed push (~120 ms) + open dwell */
#define OPP_GATE_RETURN_MS      1350    /* ~1200 ms slow backstroke + margin */
#define OPP_RELOAD_WAIT_MS      400     /* Pause before the next spin-up */
#define OPP_ARC_SPEED           68      /* Small aim spread pivot speed (%) */
#define OPP_ARC_CW_MS           110     /* Shot 2: small Right (CW) arc from center */
#define OPP_SHOTS_PER_VOLLEY    3

typedef enum {
    InitPSubState,
    Opp_ClearLobeCW,
    Opp_SpinScan,
    Opp_AdvanceAimCW,
    Opp_SpinUp,
    Opp_GateFeed,
    Opp_GateReturn,
    Opp_ReloadWait,
} SubOpponentHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Opp_ClearLobeCW",
	"Opp_SpinScan",
	"Opp_AdvanceAimCW",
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
static uint8_t  startOnLeadingEdge = FALSE;
static uint32_t aimAdvanceStartMs;

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitSubOpponentHSM(uint8_t onLeadingEdge)
{
    ES_Event returnEvent;

    shotsInVolley      = 0;
    startOnLeadingEdge = (onLeadingEdge != 0) ? TRUE : FALSE;
    CurrentState       = InitPSubState;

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
            if (startOnLeadingEdge && SensorService_GetBeacon()) {
                nextState = Opp_AdvanceAimCW;
            } else {
                nextState = SensorService_GetBeacon() ? Opp_ClearLobeCW : Opp_SpinScan;
            }
            startOnLeadingEdge  = FALSE;
            makeTransition      = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
        }
        break;

    case Opp_ClearLobeCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Started inside wide beacon lobe: continue CW past trailing edge for clean re-lock
            Sluggy_Drive(OPP_SCAN_SPEED, -OPP_SCAN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, OPP_CLEAR_LOBE_MAX_MS);
            break;

        case BEACON_LOST:
            nextState = Opp_SpinScan;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = SensorService_GetBeacon() ? Opp_SpinUp : Opp_SpinScan;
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
                nextState = Opp_SpinUp;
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
                // Small Right (CW) arc before Shot 2
                Sluggy_Drive(OPP_ARC_SPEED, -OPP_ARC_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, OPP_ARC_CW_MS);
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
