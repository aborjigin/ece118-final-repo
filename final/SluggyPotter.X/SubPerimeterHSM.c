/****************************************************************************
 * File:   SubPerimeterHSM.c
 * Description:
 *   4-Sensor Clockwise (CW) Perimeter Follower & Center-Cross Escape Sub-HSM.
 *   Uses FL (V-5), FR (V-7), RL (W-3), RR (W-5) floor tape sensors:
 *     - Ideal CW straddle: FL=Black, FR=White -> left overhang reaches 8" tower
 *     - Overhang guard:    FL=White, FR=Black -> hard right pull-in immediately
 *     - Corner hit:        FL=Black, FR=Black -> brief back + 90 deg CW pivot
 *     - Center '+' cross:  All sensors White > 700 ms (TAPE_LOST_TIMER) ->
 *                          drops back to Perim_DriveToWall to hit real boundary.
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
#define PERIM_DRIVE_SPEED       55      /* Forward search speed (%) */
#define PERIM_PIVOT_SPEED       50      /* CW alignment pivot speed (%) */
#define PERIM_CORNER_BACK_SPEED -45     /* Reverse speed at corner (%) */
#define PERIM_CORNER_TURN_SPEED 55      /* 90-deg CW corner pivot speed (%) */

#define ALIGN_CW_MS             380     /* Initial CW turn when hitting boundary */
#define ALIGN_MIN_EARLY_MS      180     /* Earliest tape lock during AlignCW */
#define CORNER_BACK_MS          100     /* Brief backup before 90-deg CW turn */
#define CORNER_TURN_MS          420     /* 90-deg CW corner turn timeout */
#define CORNER_MIN_EARLY_MS     220     /* Earliest tape lock during CornerTurn */
#define TAPE_LOST_ESCAPE_MS     700     /* >700 ms all-white => left '+' cross */
#define WALL_STABLE_MS          300     /* Minimum follow time to trust wall */

typedef enum {
    InitPSubState,
    Perim_DriveToWall,
    Perim_AlignCW,
    Perim_FollowTapeCW,
    Perim_CornerBack,
    Perim_CornerTurnCW,
} SubPerimeterHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Perim_DriveToWall",
	"Perim_AlignCW",
	"Perim_FollowTapeCW",
	"Perim_CornerBack",
	"Perim_CornerTurnCW",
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

/*
 * Applies the 4-sensor CW perimeter steering law.
 * Returns TRUE if a perpendicular corner (FL && FR) was detected.
 */
static uint8_t ApplyFollowTapeCW(uint8_t tapeMask)
{
    uint8_t fl = (tapeMask & TAPE_FL_MASK) != 0;
    uint8_t fr = (tapeMask & TAPE_FR_MASK) != 0;
    uint8_t rl = (tapeMask & TAPE_RL_MASK) != 0;

    if (fl && fr) {
        // Perpendicular boundary corner hit -> trigger corner turn
        SetTapeLostTimer(FALSE);
        return TRUE;
    }

    if (!fl && fr) {
        // OVERHANG GUARD: FL stepped outside 2" tape toward 6" border -> hard Right pull-in
        Sluggy_Drive(65, 30);
        SetTapeLostTimer(FALSE);
    } else if (fl && !fr) {
        // Ideal CW straddle along inner edge of 2" tape
        if (rl) {
            Sluggy_Drive(55, 55);   // Parallel -> straight
        } else {
            Sluggy_Drive(58, 50);   // Nose slightly left -> gentle Right trim
        }
        SetTapeLostTimer(FALSE);
    } else {
        // Both front sensors on white floor
        if (rl) {
            Sluggy_Drive(46, 58);   // Rear-left still sees tape -> gentle Left arc
        } else {
            Sluggy_Drive(44, 58);   // All white -> gentle Left arc while timing cross escape
        }
        SetTapeLostTimer(TRUE);
    }

    return FALSE;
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

            if ((tapeMask & TAPE_FL_MASK) && !(tapeMask & TAPE_FR_MASK)) {
                nextState = Perim_FollowTapeCW;
            } else if ((tapeMask & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                nextState = Perim_AlignCW;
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
            break;

        case TAPE_DETECTED:
            if ((ThisEvent.EventParam & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                nextState = Perim_AlignCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            break;

        default:
            break;
        }
        break;

    case Perim_AlignCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            stateEnterMs = ES_Timer_GetTime();
            Sluggy_Drive(PERIM_PIVOT_SPEED, -PERIM_PIVOT_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, ALIGN_CW_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (((ES_Timer_GetTime() - stateEnterMs) >= ALIGN_MIN_EARLY_MS) &&
                (ThisEvent.EventParam & TAPE_FL_MASK) &&
                !(ThisEvent.EventParam & TAPE_FR_MASK)) {
                nextState = Perim_FollowTapeCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Perim_FollowTapeCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            break;

        default:
            break;
        }
        break;

    case Perim_FollowTapeCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            stateEnterMs = ES_Timer_GetTime();
            if (ApplyFollowTapeCW(Sluggy_GetCachedTapeMask())) {
                // Already sitting on perpendicular corner -> start corner turn immediately
                Sluggy_Drive(PERIM_CORNER_BACK_SPEED, PERIM_CORNER_BACK_SPEED);
                nextState = Perim_CornerBack;
                makeTransition = TRUE;
            }
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (ApplyFollowTapeCW((uint8_t)ThisEvent.EventParam)) {
                nextState = Perim_CornerBack;
                makeTransition = TRUE;
            }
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

    case Perim_CornerBack:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_Drive(PERIM_CORNER_BACK_SPEED, PERIM_CORNER_BACK_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, CORNER_BACK_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Perim_CornerTurnCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
            break;

        default:
            break;
        }
        break;

    case Perim_CornerTurnCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            stateEnterMs = ES_Timer_GetTime();
            Sluggy_Drive(PERIM_CORNER_TURN_SPEED, -PERIM_CORNER_TURN_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, CORNER_TURN_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (((ES_Timer_GetTime() - stateEnterMs) >= CORNER_MIN_EARLY_MS) &&
                (ThisEvent.EventParam & TAPE_FL_MASK) &&
                !(ThisEvent.EventParam & TAPE_FR_MASK)) {
                nextState = Perim_FollowTapeCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                nextState = Perim_FollowTapeCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(NAV_TIMER);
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
