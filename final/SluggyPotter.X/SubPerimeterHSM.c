/****************************************************************************
 * File:   SubPerimeterHSM.c
 * Drive both wheels forward at a fixed command during perimeter testing.
 * Monitor front tape for wall detection and tape loss.
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SubPerimeterHSM.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define DRIVE_TO_WALL_TIMEOUT_MS  5000
#define PERIM_DRIVE_SPEED       55      /* Forward search speed (%) */

#define TAPE_LOST_ESCAPE_MS     700     /* >700 ms all-white => left '+' cross */
#define WALL_STABLE_MS          300     /* Minimum follow time to trust wall */

typedef enum {
    InitPSubState,
    Perim_DriveToWall,
    Perim_FollowTapeCW,
} SubPerimeterHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Perim_DriveToWall",
	"Perim_FollowTapeCW",
};


/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static SubPerimeterHSMState_t CurrentState = InitPSubState;
static uint32_t stateEnterMs = 0;
static uint8_t tapeLostTimerActive = FALSE;

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

static void SetTapeLostTimer(uint8_t shouldRun)
{
    if (shouldRun && !tapeLostTimerActive) {
        ES_Timer_InitTimer(TAPE_LOST_TIMER, TAPE_LOST_ESCAPE_MS);
        tapeLostTimerActive = TRUE;
    } else if (!shouldRun && tapeLostTimerActive) {
        ES_Timer_StopTimer(TAPE_LOST_TIMER);
        tapeLostTimerActive = FALSE;
    }
}

static void UpdateTapeLostTimer(uint8_t tapeMask)
{
    SetTapeLostTimer((tapeMask & (TAPE_FL_MASK | TAPE_FR_MASK)) == 0);
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t SubPerimeter_IsWallStable(void)
{
    return (CurrentState == Perim_FollowTapeCW) &&
           ((ES_Timer_GetTime() - stateEnterMs) >= WALL_STABLE_MS);
}

uint8_t InitSubPerimeterHSM(void)
{
    ES_Event returnEvent;

    tapeLostTimerActive = FALSE;
    CurrentState = InitPSubState;
    returnEvent = RunSubPerimeterHSM(INIT_EVENT);
    if (returnEvent.EventType == ES_NO_EVENT) {
        return TRUE;
    }
    return FALSE;
}

ES_Event RunSubPerimeterHSM(ES_Event ThisEvent)
{
    uint8_t makeTransition = FALSE;
    SubPerimeterHSMState_t nextState = CurrentState;

    ES_Tattle();

    switch (CurrentState) {
    case InitPSubState:
        if (ThisEvent.EventType == ES_INIT) {
            uint8_t tapeMask = Sluggy_GetCachedTapeMask();
            BannerChecker_ResetTowerLatch();

            if ((tapeMask & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                nextState = Perim_FollowTapeCW;
            } else {
                nextState = Perim_DriveToWall;
            }
            makeTransition = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
        }
        break;

    case Perim_DriveToWall:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            SetTapeLostTimer(FALSE);
            Sluggy_Drive(PERIM_DRIVE_SPEED, PERIM_DRIVE_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, DRIVE_TO_WALL_TIMEOUT_MS);
            break;

        case TAPE_DETECTED:
            if ((ThisEvent.EventParam & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                nextState = Perim_FollowTapeCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            break;

        default:
            /* Pass NAV_TIMER timeout to the parent to stop the robot. */
            break;
        }
        break;

    case Perim_FollowTapeCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            stateEnterMs = ES_Timer_GetTime();
            Sluggy_Drive(PERIM_DRIVE_SPEED, PERIM_DRIVE_SPEED);
            UpdateTapeLostTimer(Sluggy_GetCachedTapeMask());
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            UpdateTapeLostTimer((uint8_t)ThisEvent.EventParam);
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == TAPE_LOST_TIMER) {
                // Walked off the 36" Center '+' Cross -> drive straight to real boundary
                tapeLostTimerActive = FALSE;
                nextState = Perim_DriveToWall;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            SetTapeLostTimer(FALSE);
            break;

        default:
            break;
        }
        break;


    default:
        break;
    }

    if (makeTransition == TRUE) {
        RunSubPerimeterHSM(EXIT_EVENT);
        CurrentState = nextState;
        RunSubPerimeterHSM(ENTRY_EVENT);
    }

    ES_Tail();
    return ThisEvent;
}
