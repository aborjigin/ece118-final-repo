/****************************************************************************
 * File:   SubAvoidanceHSM.c
 * Description:
 *   Collision Recovery & Inward-Arc Obstacle Bypass Sub-HSM:
 *     - Front bump (FL=X-08 or FR=X-07):
 *         1. Avoid_BackUp:      Reverse at -76% for 800 ms (or until rear tape)
 *         2. Avoid_PivotInward: Pivot Right (+55%, -55%) into white interior (380 ms)
 *         3. Avoid_ArcBypass:   Drive forward (+55%, +55%) 600 ms around obstacle
 *                               (stops immediately if front TAPE_DETECTED occurs)
 *     - Rear bump (RL=X-10 or RR=X-09 only):
 *         1. Avoid_BackUp:      Drive forward (+60%, +60%) for 350 ms -> complete
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SubAvoidanceHSM.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define AVOID_DRIVE_SPEED       76      /* Back/forward breakaway speed (%) */
#define AVOID_PIVOT_SPEED       70      /* Inward Right pivot speed (%) */
#define AVOID_ARC_SPEED         64      /* Forward bypass speed (%) */

#define AVOID_FRONT_BACK_MS     800     /* Reverse duration after front bump */
#define AVOID_REAR_FWD_MS       280     /* Forward duration after rear bump */
#define AVOID_PIVOT_INWARD_MS   290     /* Pivot inward toward arena center */
#define AVOID_ARC_BYPASS_MS     480     /* Clear obstacle before rejoining wall */
#define AVOID_DOUBLE_BACK_MS    1000    /* Forced reverse: both front bumpers on tape */
#define AVOID_DOUBLE_CW_MS      500     /* Forced CW turn after that reverse */

typedef enum {
    InitPSubState,
    Avoid_BackUp,
    Avoid_PivotInward,
    Avoid_ArcBypass,
} SubAvoidanceHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Avoid_BackUp",
	"Avoid_PivotInward",
	"Avoid_ArcBypass",
};


/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static SubAvoidanceHSMState_t CurrentState = InitPSubState;
static AvoidReason_t triggerReason = AVOID_REASON_BUMP;
static uint16_t triggerMask = 0;
static uint8_t forceDoubleOnTape = FALSE;

static uint8_t DoubleBumpOnTape(void)
{
    uint8_t bothFront = (uint8_t)((triggerMask & BUMP_FRONT_MASK) == BUMP_FRONT_MASK);
    uint8_t onTape = (uint8_t)((Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK) != 0);

    return (uint8_t)((triggerReason == AVOID_REASON_BUMP) && bothFront && onTape);
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

void SubAvoidance_SetTrigger(AvoidReason_t reason, uint16_t mask)
{
    triggerReason = reason;
    triggerMask   = mask;
}

uint8_t InitSubAvoidanceHSM(void)
{
    ES_Event returnEvent;

    CurrentState = InitPSubState;
    returnEvent = RunSubAvoidanceHSM(INIT_EVENT);
    if (returnEvent.EventType == ES_NO_EVENT) {
        return TRUE;
    }
    return FALSE;
}

ES_Event RunSubAvoidanceHSM(ES_Event ThisEvent)
{
    uint8_t makeTransition = FALSE;
    SubAvoidanceHSMState_t nextState = CurrentState;
    uint8_t isFrontTrigger = ((triggerMask & BUMP_FRONT_MASK) != 0) || (triggerMask == 0);

    ES_Tattle();

    switch (CurrentState) {
    case InitPSubState:
        if (ThisEvent.EventType == ES_INIT) {
            forceDoubleOnTape = DoubleBumpOnTape();
            nextState = Avoid_BackUp;
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
        }
        break;

    case Avoid_BackUp:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            if (triggerReason == AVOID_REASON_TAPE) {
                isFrontTrigger = (triggerMask & TAPE_FRONT_MASK) != 0;
            }
            if (forceDoubleOnTape) {
                // Both front bumpers while on the tape. Finish this reverse.
                Sluggy_Drive(-AVOID_DRIVE_SPEED, -AVOID_DRIVE_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, AVOID_DOUBLE_BACK_MS);
            } else if (isFrontTrigger) {
                Sluggy_Drive(-AVOID_DRIVE_SPEED, -AVOID_DRIVE_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, AVOID_FRONT_BACK_MS);
            } else {
                // Rear bump -> drive forward to break contact
                Sluggy_Drive(AVOID_DRIVE_SPEED, AVOID_DRIVE_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, AVOID_REAR_FWD_MS);
            }
            break;

        case TAPE_DETECTED:
            if (forceDoubleOnTape) {
                ThisEvent.EventType = ES_NO_EVENT;
                break;
            }
            if (isFrontTrigger && ((ThisEvent.EventParam & TAPE_REAR_MASK) != 0)) {
                // Don't back over rear perimeter tape! Pivot inward immediately
                nextState = Avoid_PivotInward;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                if (forceDoubleOnTape || isFrontTrigger) {
                    nextState = Avoid_PivotInward;
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
                } else {
                    // Rear breakaway complete -> let NAV_TIMER bubble to SluggyHSM
                    Sluggy_StopMotors();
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

    case Avoid_PivotInward:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            // Pivot Right CW inward into open white arena (away from outer border)
            Sluggy_Drive(AVOID_PIVOT_SPEED, -AVOID_PIVOT_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, forceDoubleOnTape ? AVOID_DOUBLE_CW_MS : AVOID_PIVOT_INWARD_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (forceDoubleOnTape) {
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                if (forceDoubleOnTape) {
                    // Reverse and CW are done. Let the timeout resume forward driving.
                    Sluggy_StopMotors();
                } else {
                    nextState = Avoid_ArcBypass;
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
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

    case Avoid_ArcBypass:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_Drive(AVOID_ARC_SPEED, AVOID_ARC_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, AVOID_ARC_BYPASS_MS);
            break;

        case TAPE_DETECTED:
            if ((ThisEvent.EventParam & TAPE_FRONT_MASK) != 0) {
                // Reached boundary tape early -> stop & bubble TAPE_DETECTED up
                // to AvoidanceState so SluggyHSM rejoins PerimeterSearchState!
                Sluggy_StopMotors();
            } else {
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            // Let NAV_TIMER completion bubble up to SluggyHSM -> PerimeterSearchState
            if (ThisEvent.EventParam == NAV_TIMER) {
                Sluggy_StopMotors();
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

    default:
        break;
    }

    if (makeTransition == TRUE) {
        RunSubAvoidanceHSM(EXIT_EVENT);
        CurrentState = nextState;
        RunSubAvoidanceHSM(ENTRY_EVENT);
    }

    ES_Tail();
    return ThisEvent;
}
