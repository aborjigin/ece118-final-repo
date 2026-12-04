/****************************************************************************
 * File:   SubPerimeterHSM.c
 * Description:
 *   4-Sensor Max-Overhang Clockwise (CW) Perimeter Follower Sub-HSM.
 *   Uses FL (V-5), FR (V-7), RL (W-3), RR (W-5) floor tape sensors (~2" spacing):
 *     - Target CW align:   FL=0, RL=0 fully outside 2" tape in outer white border;
 *                          FR=1, RR=1 riding 2" black tape as hard outer boundary
 *                          to push the left-facing detector close to the tower.
 *     - Drifted inward:    FL=1, FR=0 -> push left toward outer boundary.
 *     - Centered/Corner:   FL=1, FR=1 -> push left across tape; if >=280 ms,
 *                          turn 90 deg CW corner.
 *     - Outer drop/Corner: FL=0, FR=0 after SIDE_OUTSIDE -> sharp CW right pull-in;
 *                          if >=280 ms, turn 90 deg CW corner.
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
#define PERIM_DRIVE_SPEED       56      /* Calm interior drive-to-wall speed (%) */
#define ESCAPE_CROSS_SPEED      58      /* Straight outward drive off '+' cross tip (%) */
#define FOLLOW_SPEED            54      /* Controlled tape-follow groove speed (%) */
#define PERIM_PIVOT_SPEED       58      /* CW alignment pivot speed (%) */
#define MERGE_LEFT_SPEED        58      /* Forward CW arc after front-right finds the tape */
#define MERGE_RIGHT_SPEED       52
#define PERIM_CORNER_BACK_SPEED -64     /* Reverse speed at corner (%) */
#define PERIM_CORNER_TURN_SPEED 62      /* 90-deg CW corner pivot speed (%) */
#define PERIM_TURN_INNER_SPEED  -62     /* Symmetric CW spin in place at corners */

#define APPROACH_BACK_MS        110     /* Short brake-reverse when first touching a wall */
#define CORNER_BACK_MS          190     /* Full ~2.3" pull-back at 90-deg corners */
#define ALIGN_MIN_TURN_MS       110     /* Min CW align before locking !FL && FR */
#define ALIGN_SEEK_TURN_MS      270     /* Remaining CW align lock window */
#define MERGE_TIMEOUT_MS        330     /* Time for the rear-right sensor to settle onto tape */
#define CORNER_MIN_TURN_MS      210     /* Mandatory ~62-deg CW turn after CornerBack */
#define OUTER_DROP_MIN_TURN_MS  135     /* Min CW turn when probing '+' cross tip */
#define CORNER_SEEK_CROSS_MS    135     /* ~90-deg total CW probe when !onOuterPerimeter */
#define CORNER_SEEK_OUTER_MS    260     /* Generous seek window on outer perimeter (~470 ms max) */
#define CORNER_BOTH_MS          300     /* Allows smooth FL=1,FR=1 feathering without bouncing */
#define OUTER_DROP_CORNER_MS    160     /* Smooth pull-in window before declaring corner/tip */
#define FRONT_CROSS_WINDOW_MS   450U    /* Catches skewed 11 -> 10 -> 00 and 11 -> 01 -> 00 */
#define OUTER_WALL_CONFIRM_MS   1850U   /* >22" continuous wall (>17" '+' cross arm) => Outer! */
#define ESCAPE_CROSS_MIN_MS     450U    /* Min open-floor travel to confirm outer perimeter hit */
#define TAPE_LOST_ESCAPE_MS     420     /* All-white escape timer when !onOuterPerimeter */
#define OUTER_REACQUIRE_MS      950     /* Long interior reacquire timer when onOuterPerimeter */
#define WALL_STABLE_MS          220     /* Minimum follow time to trust wall */

typedef enum {
    InitPSubState,
    Perim_DriveToWall,
    Perim_EscapeCross,
    Perim_AlignCW,
    Perim_MergeCW,
    Perim_FollowTapeCW,
    Perim_CornerBack,
    Perim_CornerTurnCW,
} SubPerimeterHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Perim_DriveToWall",
	"Perim_EscapeCross",
	"Perim_AlignCW",
	"Perim_MergeCW",
	"Perim_FollowTapeCW",
	"Perim_CornerBack",
	"Perim_CornerTurnCW",
};


/*******************************************************************************
 * PRIVATE TYPES & MODULE VARIABLES                                            *
 ******************************************************************************/
typedef enum {
    SIDE_INSIDE = 0,
    SIDE_OUTSIDE = 1
} TapeSide_t;

typedef enum {
    CORNER_TIMER_NONE = 0,
    CORNER_TIMER_BOTH = 1,
    CORNER_TIMER_OUTER_DROP = 2
} CornerTimerMode_t;

static SubPerimeterHSMState_t CurrentState = InitPSubState;
static uint32_t stateEnterMs = 0;
static uint8_t tapeLostTimerActive = FALSE;
static TapeSide_t frontSideLatch = SIDE_INSIDE;
static TapeSide_t rearSideLatch  = SIDE_INSIDE;
static CornerTimerMode_t cornerTimerMode = CORNER_TIMER_NONE;
static uint8_t  frontBothRecent        = FALSE; /* Saw FL&&FR within FRONT_CROSS_WINDOW_MS */
static uint32_t lastFrontBothMs        = 0;
static uint8_t  turnMinDone            = FALSE; /* Mandatory min CW turn phase completed */
static uint8_t  cornerTurnFromDrop     = FALSE; /* CornerTurn entered directly from outer drop */
static uint8_t  onOuterPerimeter       = FALSE; /* Confirmed 80" outer boundary (not 36" '+' cross) */
static uint8_t  approachBackOnly       = FALSE; /* TRUE: brief brake-back -> AlignCW */
static uint8_t  sawTapeInTurn          = FALSE; /* Saw FL|FR during CornerTurnCW (wall vs cross tip) */
static uint8_t  enterFromWall          = FALSE; /* Next init returns from wall-adjacent SubTower */
static uint8_t  enterWasOutside        = FALSE; /* Front-left was outside tape on SubTower exit */

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

static uint8_t FrontOnRightTape(uint8_t tapeMask)
{
    return (tapeMask & TAPE_FRONT_MASK) == TAPE_FR_MASK;
}

static uint8_t RearOnRightTape(uint8_t tapeMask)
{
    return (tapeMask & TAPE_REAR_MASK) == TAPE_RR_MASK;
}

static void SetTapeLostTimer(uint8_t shouldRun)
{
    if (shouldRun && !tapeLostTimerActive) {
        ES_Timer_InitTimer(TAPE_LOST_TIMER,
                onOuterPerimeter ? OUTER_REACQUIRE_MS : TAPE_LOST_ESCAPE_MS);
        tapeLostTimerActive = TRUE;
    } else if (!shouldRun && tapeLostTimerActive) {
        ES_Timer_StopTimer(TAPE_LOST_TIMER);
        tapeLostTimerActive = FALSE;
    }
}

static void SetCornerTimer(CornerTimerMode_t mode, uint16_t durationMs)
{
    if (mode == CORNER_TIMER_NONE) {
        if (cornerTimerMode != CORNER_TIMER_NONE) {
            ES_Timer_StopTimer(NAV_TIMER);
            cornerTimerMode = CORNER_TIMER_NONE;
        }
    } else if (cornerTimerMode != mode) {
        ES_Timer_InitTimer(NAV_TIMER, durationMs);
        cornerTimerMode = mode;
    }
}

/*
 * Applies the 4-sensor max-overhang CW steering law:
 * FL=0, RL=0 pushed outside the 2" boundary tape; FR=1, RR=1 riding the tape.
 *
 * Returns TRUE when the front pair went 11 -> 00 (both front sensors crossed a
 * tape line head-on). That only happens at a corner (perpendicular tape ahead)
 * or when the robot drove straight across the boundary, so the nose is already
 * past the edge. The caller must back up and turn CW immediately.
 */
static uint8_t ApplyFollowTapeCW(uint8_t tapeMask)
{
    uint8_t  fl = (tapeMask & TAPE_FL_MASK) != 0;
    uint8_t  fr = (tapeMask & TAPE_FR_MASK) != 0;
    uint8_t  rl = (tapeMask & TAPE_RL_MASK) != 0;
    uint8_t  rr = (tapeMask & TAPE_RR_MASK) != 0;
    uint32_t nowMs = ES_Timer_GetTime();

    if (!onOuterPerimeter && (fl || fr) && ((nowMs - stateEnterMs) >= OUTER_WALL_CONFIRM_MS)) {
        onOuterPerimeter = TRUE;
    }

    if (frontBothRecent && ((nowMs - lastFrontBothMs) > FRONT_CROSS_WINDOW_MS)) {
        frontBothRecent = FALSE;
    }

    if (!rl && rr) {
        rearSideLatch = SIDE_OUTSIDE;
    } else if (rl && !rr) {
        rearSideLatch = SIDE_INSIDE;
    }

    if (!fl && !fr && frontBothRecent) {
        // Crossed tape head-on (11->00 / 11->10->00 / 11->01->00): stop and pull back.
        frontBothRecent = FALSE;
        frontSideLatch  = SIDE_OUTSIDE;
        SetTapeLostTimer(FALSE);
        SetCornerTimer(CORNER_TIMER_NONE, 0);
        Sluggy_StopMotors();
        return TRUE;
    }

    if (!fl && fr) {
        // Case 1: FL=0, FR=1 — TARGET max overhang! Keep frontBothRecent until it expires
        // so skewed 11 -> 01 -> 00 crossings are still caught.
        frontSideLatch = SIDE_OUTSIDE;
        SetTapeLostTimer(FALSE);
        SetCornerTimer(CORNER_TIMER_NONE, 0);

        if (frontBothRecent && ((nowMs - lastFrontBothMs) <= 150U)) {
            Sluggy_Drive(44, 44);
        } else if (!rl && rr) {
            Sluggy_Drive(55, 52);   // All 4 in groove: subtle 3% inward hold bias
        } else if (rl) {
            Sluggy_Drive(58, 42);   // Rear slightly inward -> smooth right straighten
        } else if (rearSideLatch == SIDE_OUTSIDE) {
            Sluggy_Drive(48, 56);   // Gentle left so RR slides onto tape
        } else {
            Sluggy_Drive(58, 36);   // Smooth forward right arc to roll rear onto tape
        }
    } else if (fl && !fr) {
        // Case 2: FL=1, FR=0 - drifted inward or merging smoothly from interior
        SetTapeLostTimer(FALSE);
        if (frontBothRecent) {
            Sluggy_Drive(42, 42);
            SetCornerTimer(CORNER_TIMER_BOTH, CORNER_BOTH_MS);
        } else {
            frontSideLatch = SIDE_INSIDE;
            SetCornerTimer(CORNER_TIMER_NONE, 0);
            if ((!rl && rr) || (rearSideLatch == SIDE_OUTSIDE)) {
                Sluggy_Drive(44, 58);
            } else if (rl) {
                Sluggy_Drive(47, 56);
            } else {
                Sluggy_Drive(56, 38);   // Smooth forward-right merge onto groove
            }
        }
    } else if (fl && fr) {
        // Case 3: FL=1, FR=1 - feathering outer edge OR perpendicular 90-deg corner.
        frontBothRecent = TRUE;
        lastFrontBothMs = nowMs;
        SetTapeLostTimer(FALSE);
        Sluggy_Drive(48, 55);
        SetCornerTimer(CORNER_TIMER_BOTH, CORNER_BOTH_MS);
    } else {
        // Case 4: FL=0, FR=0 - off front tape
        if (frontSideLatch == SIDE_OUTSIDE) {
            SetTapeLostTimer(FALSE);
            Sluggy_Drive(56, 16);   // Smooth tight CW pull-in back onto FR=1
            SetCornerTimer(CORNER_TIMER_OUTER_DROP, OUTER_DROP_CORNER_MS);
        } else {
            SetCornerTimer(CORNER_TIMER_NONE, 0);
            if (rl || rr) {
                Sluggy_Drive(47, 56);
            } else {
                Sluggy_Drive(48, 56);
            }
            SetTapeLostTimer(TRUE);
        }
    }
    return FALSE;
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

void SubPerimeter_NotifyFromWall(uint8_t wasOutsideTape)
{
    enterFromWall   = TRUE;
    enterWasOutside = (wasOutsideTape != 0);
}

void SubPerimeter_ResetMatch(void)
{
    onOuterPerimeter = FALSE;
    enterFromWall    = FALSE;
    enterWasOutside  = FALSE;
}

uint8_t SubPerimeter_IsWallStable(void)
{
    return (CurrentState == Perim_FollowTapeCW) &&
           FrontOnRightTape(Sluggy_GetCachedTapeMask()) &&
           ((ES_Timer_GetTime() - stateEnterMs) >= WALL_STABLE_MS);
}

uint8_t InitSubPerimeterHSM(void)
{
    ES_Event returnEvent;

    tapeLostTimerActive = FALSE;
    frontSideLatch      = SIDE_INSIDE;
    rearSideLatch       = SIDE_INSIDE;
    cornerTimerMode     = CORNER_TIMER_NONE;
    frontBothRecent     = FALSE;
    lastFrontBothMs     = 0;
    turnMinDone         = FALSE;
    cornerTurnFromDrop  = FALSE;
    approachBackOnly    = FALSE;
    sawTapeInTurn       = FALSE;
    CurrentState        = InitPSubState;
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
            uint8_t tapeMask   = Sluggy_GetCachedTapeMask();
            uint8_t fromWall   = enterFromWall;
            uint8_t wasOutside = enterWasOutside;
            enterFromWall      = FALSE;
            enterWasOutside    = FALSE;
            BannerChecker_ResetTowerLatch();

            if (FrontOnRightTape(tapeMask)) {
                nextState = RearOnRightTape(tapeMask) ? Perim_FollowTapeCW : Perim_MergeCW;
            } else if (fromWall) {
                if ((tapeMask & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                    nextState = Perim_FollowTapeCW;
                } else if (wasOutside || ((tapeMask & (TAPE_RL_MASK | TAPE_RR_MASK)) != 0)) {
                    approachBackOnly = FALSE;
                    nextState = Perim_CornerBack;
                } else {
                    nextState = Perim_FollowTapeCW;
                }
            } else if ((tapeMask & TAPE_FRONT_MASK) != 0) {
                approachBackOnly = TRUE;
                nextState = Perim_CornerBack;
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
            frontBothRecent = FALSE;
            if ((Sluggy_GetCachedTapeMask() & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                approachBackOnly = TRUE;
                nextState = Perim_CornerBack;
                makeTransition = TRUE;
            } else {
                Sluggy_Drive(PERIM_DRIVE_SPEED, PERIM_DRIVE_SPEED);
            }
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if ((ThisEvent.EventParam & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                // Front hit boundary: brief brake-back before aligning CW onto tape.
                approachBackOnly = TRUE;
                nextState = Perim_CornerBack;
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

    case Perim_EscapeCross:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            stateEnterMs    = ES_Timer_GetTime();
            SetTapeLostTimer(FALSE);
            frontBothRecent = FALSE;
            Sluggy_Drive(ESCAPE_CROSS_SPEED, ESCAPE_CROSS_SPEED);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if ((ThisEvent.EventParam & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                if ((ES_Timer_GetTime() - stateEnterMs) >= ESCAPE_CROSS_MIN_MS) {
                    onOuterPerimeter = TRUE;
                }
                approachBackOnly = TRUE;
                nextState = Perim_CornerBack;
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
            turnMinDone  = FALSE;
            Sluggy_Drive(PERIM_PIVOT_SPEED, -PERIM_PIVOT_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, ALIGN_MIN_TURN_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (turnMinDone && FrontOnRightTape((uint8_t)ThisEvent.EventParam)) {
                nextState = Perim_MergeCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                if (!turnMinDone) {
                    uint8_t curMask = Sluggy_GetCachedTapeMask();
                    turnMinDone = TRUE;
                    if (FrontOnRightTape(curMask)) {
                        nextState = Perim_MergeCW;
                        makeTransition = TRUE;
                    } else {
                        ES_Timer_InitTimer(NAV_TIMER, ALIGN_SEEK_TURN_MS);
                    }
                } else {
                    nextState = Perim_CornerBack;
                    makeTransition = TRUE;
                }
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

    case Perim_MergeCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint8_t tapeMask = Sluggy_GetCachedTapeMask();
            if (!FrontOnRightTape(tapeMask)) {
                nextState = Perim_CornerBack;
                makeTransition = TRUE;
            } else if (RearOnRightTape(tapeMask)) {
                nextState = Perim_FollowTapeCW;
                makeTransition = TRUE;
            } else if (ThisEvent.EventType == ES_ENTRY) {
                stateEnterMs = ES_Timer_GetTime();
                Sluggy_Drive(MERGE_LEFT_SPEED, MERGE_RIGHT_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, MERGE_TIMEOUT_MS);
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                if ((ES_Timer_GetTime() - stateEnterMs) >= MERGE_TIMEOUT_MS) {
                    uint8_t tapeMask = Sluggy_GetCachedTapeMask();
                    nextState = (FrontOnRightTape(tapeMask) && RearOnRightTape(tapeMask))
                                ? Perim_FollowTapeCW : Perim_CornerBack;
                    makeTransition = TRUE;
                }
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
        case ES_ENTRY: {
            uint8_t initMask = Sluggy_GetCachedTapeMask();
            stateEnterMs     = ES_Timer_GetTime();
            frontSideLatch   = (!(initMask & TAPE_FL_MASK) && (initMask & TAPE_FR_MASK))
                               ? SIDE_OUTSIDE : SIDE_INSIDE;
            rearSideLatch    = (!(initMask & TAPE_RL_MASK) && (initMask & TAPE_RR_MASK))
                               ? SIDE_OUTSIDE : SIDE_INSIDE;
            cornerTimerMode  = CORNER_TIMER_NONE;
            frontBothRecent  = FALSE;
            lastFrontBothMs  = 0;
            BannerChecker_ResetTowerLatch();
            if (ApplyFollowTapeCW(initMask)) {
                approachBackOnly   = FALSE;
                cornerTurnFromDrop = FALSE;
                nextState = Perim_CornerBack;
                makeTransition = TRUE;
            }
            break;
        }

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (ApplyFollowTapeCW((uint8_t)ThisEvent.EventParam)) {
                approachBackOnly   = FALSE;
                cornerTurnFromDrop = FALSE;
                nextState = Perim_CornerBack;
                makeTransition = TRUE;
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                CornerTimerMode_t firedMode = cornerTimerMode;
                ThisEvent.EventType = ES_NO_EVENT;
                if (firedMode == CORNER_TIMER_NONE) {
                    break;
                }
                cornerTimerMode = CORNER_TIMER_NONE;
                if ((firedMode == CORNER_TIMER_OUTER_DROP) && !onOuterPerimeter) {
                    // Suspected '+' cross tip: probe ~90 deg CW without backing onto cross arm
                    cornerTurnFromDrop = TRUE;
                    nextState = Perim_CornerTurnCW;
                } else {
                    // Confirmed Outer Perimeter corner (or 11 corner): ALWAYS back up safely first!
                    approachBackOnly   = FALSE;
                    cornerTurnFromDrop = FALSE;
                    nextState = Perim_CornerBack;
                }
                makeTransition = TRUE;
            } else if (ThisEvent.EventParam == TAPE_LOST_TIMER) {
                if (tapeLostTimerActive) {
                    tapeLostTimerActive = FALSE;
                    if ((Sluggy_GetCachedTapeMask() & TAPE_REAR_MASK) != 0) {
                        approachBackOnly = FALSE;
                        cornerTurnFromDrop = FALSE;
                        nextState = Perim_CornerBack;
                    } else {
                        nextState = onOuterPerimeter ? Perim_DriveToWall : Perim_EscapeCross;
                    }
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            SetTapeLostTimer(FALSE);
            SetCornerTimer(CORNER_TIMER_NONE, 0);
            BannerChecker_ResetTowerLatch();
            break;

        default:
            break;
        }
        break;

    case Perim_CornerBack:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_Drive(PERIM_CORNER_BACK_SPEED, PERIM_CORNER_BACK_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, approachBackOnly ? APPROACH_BACK_MS : CORNER_BACK_MS);
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                if (approachBackOnly) {
                    approachBackOnly = FALSE;
                    nextState = Perim_AlignCW;
                } else {
                    nextState = Perim_CornerTurnCW;
                }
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
        case ES_ENTRY: {
            uint16_t minTurnMs = cornerTurnFromDrop ? OUTER_DROP_MIN_TURN_MS : CORNER_MIN_TURN_MS;
            cornerTurnFromDrop = FALSE;
            stateEnterMs       = ES_Timer_GetTime();
            turnMinDone        = FALSE;
            sawTapeInTurn      = FALSE;
            Sluggy_Drive(PERIM_CORNER_TURN_SPEED, PERIM_TURN_INNER_SPEED);
            ES_Timer_InitTimer(NAV_TIMER, minTurnMs);
            break;
        }

        case TAPE_DETECTED:
        case TAPE_CLEARED:
            if (((ES_Timer_GetTime() - stateEnterMs) >= 90U) &&
                ((ThisEvent.EventParam & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0)) {
                sawTapeInTurn = TRUE;
            }
            if (turnMinDone &&
                ((!(ThisEvent.EventParam & TAPE_FL_MASK) && (ThisEvent.EventParam & TAPE_FR_MASK)) ||
                 (onOuterPerimeter && ((ThisEvent.EventParam & TAPE_FR_MASK) != 0)))) {
                nextState = Perim_FollowTapeCW;
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == NAV_TIMER) {
                uint8_t curMask = Sluggy_GetCachedTapeMask();
                if (!turnMinDone) {
                    turnMinDone = TRUE;
                    if ((curMask & (TAPE_FL_MASK | TAPE_FR_MASK)) != 0) {
                        sawTapeInTurn = TRUE;
                    }
                    if ((!(curMask & TAPE_FL_MASK) && (curMask & TAPE_FR_MASK)) ||
                        (onOuterPerimeter && ((curMask & TAPE_FR_MASK) != 0))) {
                        nextState = Perim_FollowTapeCW;
                        makeTransition = TRUE;
                    } else {
                        ES_Timer_InitTimer(NAV_TIMER,
                            onOuterPerimeter ? CORNER_SEEK_OUTER_MS : CORNER_SEEK_CROSS_MS);
                    }
                } else {
                    if (!onOuterPerimeter && !sawTapeInTurn &&
                        ((curMask & (TAPE_FL_MASK | TAPE_FR_MASK)) == 0)) {
                        // Probed ~90 deg CW at tape end and saw NO perpendicular wall -> '+' Cross Tip!
                        nextState = Perim_EscapeCross;
                    } else {
                        nextState = Perim_FollowTapeCW;
                    }
                    makeTransition = TRUE;
                }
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
