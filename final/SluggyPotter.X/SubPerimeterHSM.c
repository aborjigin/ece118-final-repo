/****************************************************************************
 * File:   SubPerimeterHSM.c
 * Description:
 *   Clockwise perimeter follower with three sensors across the 2-inch tape
 *   at the front and a single center sensor at the rear.
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "AD.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SubPerimeterHSM.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define PERIM_DRIVE_SPEED       55      /* Forward search speed (%) */
#define PERIM_FOLLOW_SPEED      50      /* Line following speed (%) */
#define PERIM_PIVOT_SPEED       50      /* CW alignment pivot speed (%) */
#define PERIM_CORNER_BACK_SPEED -45     /* Reverse speed at corner (%) */
#define PERIM_CORNER_TURN_SPEED 55      /* 90-deg CW corner pivot speed (%) */

#define ALIGN_CW_MS             380     /* Initial CW turn when hitting boundary */
#define ALIGN_MIN_EARLY_MS      180     /* Earliest tape lock during AlignCW */
#define CORNER_BACK_MS          100     /* Brief backup before 90-deg CW turn */
#define CORNER_TURN_MS          420     /* 90-deg CW corner turn timeout */
#define CORNER_MIN_EARLY_MS     220     /* Earliest tape lock during CornerTurn */
#define TAPE_LOST_ESCAPE_MS     300     /* Bound the sweep before wider reacquisition */
#define WALL_STABLE_MS          300     /* Minimum follow time to trust wall */
#define STEER_UPDATE_MS          10
#define CORNER_OVERLAP_MS       160     /* Sustained center and one flank */
#define FLANK_ONLY_RECOVERY_MS  260     /* Give a flank-only reading time to recenter */
#define STEER_PERCENT_PER_STEP   4
#define CENTER_REACQUIRE_TRIM   10     /* Per-wheel correction when only a flank sees black */
#define CENTER_REACQUIRE_SLOW    6     /* Reduce forward speed until the center sees black */
#define FLANK_ADC_DEADBAND       36     /* Ignore small differences between the flanks */
#define FLANK_ADC_PER_PERCENT    36
#define FLANK_TRIM_LIMIT          3     /* Maximum fine correction per wheel (%) */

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
static uint8_t correctionFlank;
static uint32_t correctionSinceMs;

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

static uint8_t FrontLocked(uint8_t mask)
{
    return (mask & TAPE_FC_MASK) &&
           (mask & (TAPE_FL_MASK | TAPE_FR_MASK)) != (TAPE_FL_MASK | TAPE_FR_MASK);
}

// Use the analog flanks to detect drift before either digital tape bit changes.
static int8_t CenteredTrim(void)
{
    int16_t left = (int16_t)Sluggy_ReadTapeSensor(TAPE_FL_AD_PIN);
    int16_t right = (int16_t)Sluggy_ReadTapeSensor(TAPE_FR_AD_PIN);
#if TAPE_DARK_IS_HIGH
    int16_t difference = right - left;
#else
    int16_t difference = left - right;
#endif
    if (difference >= -FLANK_ADC_DEADBAND && difference <= FLANK_ADC_DEADBAND) {
        return 0;
    }

    int16_t trim = difference / FLANK_ADC_PER_PERCENT;
    if (trim > FLANK_TRIM_LIMIT) {
        return FLANK_TRIM_LIMIT;
    }
    if (trim < -FLANK_TRIM_LIMIT) {
        return -FLANK_TRIM_LIMIT;
    }
    return (int8_t)trim;
}

uint8_t SubPerimeter_Steer(uint8_t tapeMask, int8_t speed)
{
    uint8_t front = tapeMask & TAPE_FRONT_MASK;
    uint8_t rearOnTape = (tapeMask & TAPE_RC_MASK) != 0;
    if ((front & (TAPE_FL_MASK | TAPE_FR_MASK)) == (TAPE_FL_MASK | TAPE_FR_MASK)) {
        Sluggy_StopMotors();
        return TRUE;
    }
    if (!front && !rearOnTape) {
        // Ambiguous white floor: pivot toward the interior while seeking tape.
        Sluggy_Drive(PERIM_PIVOT_SPEED, -PERIM_PIVOT_SPEED);
    } else {
        int8_t correction;
        if (!front) {
            speed -= CENTER_REACQUIRE_SLOW;
            correction = STEER_PERCENT_PER_STEP;  // Rear-only lock: ease inward.
        } else if (front == TAPE_FC_MASK) {
            correction = CenteredTrim();
        } else {
            int8_t trim = STEER_PERCENT_PER_STEP;
            if (!(front & TAPE_FC_MASK)) {
                speed -= CENTER_REACQUIRE_SLOW;
                trim = CENTER_REACQUIRE_TRIM;
            }
            correction = (front & TAPE_FR_MASK) ? trim : -trim;
        }
        Sluggy_Drive(speed + correction, speed - correction);
    }
    return FALSE;
}

static uint8_t ApplyFollowTapeCW(uint8_t mask)
{
    uint8_t flank = mask & (TAPE_FL_MASK | TAPE_FR_MASK);
    if (flank == TAPE_FL_MASK || flank == TAPE_FR_MASK) {
        uint32_t now = ES_Timer_GetTime();
        uint16_t dwellMs = (mask & TAPE_FC_MASK) ? CORNER_OVERLAP_MS : FLANK_ONLY_RECOVERY_MS;
        if (flank != correctionFlank) {
            correctionFlank = flank;
            correctionSinceMs = now;
        } else if (now - correctionSinceMs >= dwellMs) {
            return TRUE;
        }
    } else {
        correctionFlank = 0;
    }
    SetTapeLostTimer((mask & TAPE_FRONT_MASK) == 0);
    return SubPerimeter_Steer(mask, PERIM_FOLLOW_SPEED);
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t SubPerimeter_IsWallStable(void)
{
    return (CurrentState == Perim_FollowTapeCW) &&
           (Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK) == TAPE_FC_MASK &&
           (Sluggy_GetCachedTapeMask() & TAPE_RC_MASK) &&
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

            if (FrontLocked(tapeMask) && (tapeMask & TAPE_RC_MASK)) {
                nextState = Perim_FollowTapeCW;
            } else if ((tapeMask & TAPE_FRONT_MASK) != 0) {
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
            if ((ThisEvent.EventParam & TAPE_FRONT_MASK) != 0) {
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
                FrontLocked((uint8_t)ThisEvent.EventParam)) {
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
            correctionFlank = 0;
            if (ApplyFollowTapeCW(Sluggy_GetCachedTapeMask())) {
                // Already sitting on perpendicular corner -> start corner turn immediately
                Sluggy_Drive(PERIM_CORNER_BACK_SPEED, PERIM_CORNER_BACK_SPEED);
                nextState = Perim_CornerBack;
                makeTransition = TRUE;
            } else {
                ES_Timer_InitTimer(PERIM_STEER_TIMER, STEER_UPDATE_MS);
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
            if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                if (ApplyFollowTapeCW(Sluggy_GetCachedTapeMask())) {
                    nextState = Perim_CornerBack;
                    makeTransition = TRUE;
                } else {
                    ES_Timer_InitTimer(PERIM_STEER_TIMER, STEER_UPDATE_MS);
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == TAPE_LOST_TIMER && tapeLostTimerActive) {
                // Reacquire after leaving the line or the center '+' cross.
                tapeLostTimerActive = FALSE;
                nextState = (Sluggy_GetCachedTapeMask() & TAPE_REAR_MASK) ? Perim_CornerBack : Perim_DriveToWall;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            ES_Timer_StopTimer(PERIM_STEER_TIMER);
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
                (ThisEvent.EventParam & TAPE_FRONT_MASK) == TAPE_FC_MASK) {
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
