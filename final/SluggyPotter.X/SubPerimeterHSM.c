/****************************************************************************
 * File:   SubPerimeterHSM.c
 * Description:
 *   Event-driven ES_Framework Sub-HSM for clockwise perimeter tape capture
 *   and following using 3 front tape sensors (FL=V05, FC=V06, FR=V07) and
 *   1 rear-center tape sensor (RC=W04).
 *
 *   Design highlights:
 *     - Responds instantaneously to TAPE_DETECTED / TAPE_CLEARED events.
 *     - Uses dedicated timers PERIM_STATE_TIMER (12) and PERIM_STEER_TIMER (11)
 *       with stale-timeout timestamp guards (never touches NAV_TIMER).
 *     - Distinguishes shallow CW (FL), moderate CW (FC/FL+FC), and steep or
 *       obtuse anti-CW (FR/wide) perimeter entries so the robot never crosses
 *       out of bounds or follows the perimeter backwards (CCW).
 *     - Handles 90-deg CW outer corners (front off tape into white margin)
 *       and escapes 36" center '+' cross intersections and dead-end tips.
 ****************************************************************************/

#include <stdint.h>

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
/* Timings (ms) */
#define SEEK_WATCHDOG_MS        5500U   /* Exceeds full 113" arena diagonal */
#define ENTRY_ADVANCE_MS         145U   /* FL-only shallow hit advance to FC */
#define ENTRY_BACKOFF_MS         185U   /* Reverse clearance for steep/FC/obtuse hit */
#define CORNER_BACKOFF_MS        100U   /* Reverse clearance before CW corner (85% rear axle) */
#define ENTRY_TURN_MIN_MS        195U   /* ~55 deg CW bite after backoff */
#define ENTRY_TURN_MAX_MS        620U   /* Max entry turn before stepping in */
#define ENTRY_PIVOT_MIN_MS        45U   /* Min CW pivot when FL+FC hit without FR */
#define ENTRY_PIVOT_MAX_MS       480U   /* Max CW pivot safety timeout */
#define ENTRY_NIBBLE_CW_MS        50U   /* Post-step-in CW straighten-out nibble */
#define CLEAR_DWELL_MS            20U   /* Stable off-tape confirmation window */
#define ENTRY_STEP_MAX_MS        520U   /* Max rejoin arc back onto wall */
#define STEP_FL_HANDOFF_MS       105U   /* FL-only hold before handing to Follow */
#define BRIDGE_GAP_MS             35U   /* Brief seam gap bridge before corner */
#define BRIDGE_GAP_RC_MS          75U   /* Extended fan-gap bridge while RC tracks tape */
#define FOLLOW_TRIM_MS            25U   /* 40 Hz analog trim refresh in Follow */
#define FLANK_STUCK_MAX_MS       800U   /* Safety escape if stuck off-center */
#define WALL_LOCK_MS             210U   /* Sustained FC+RC lock for tower entry */
#define CORNER_BLANK_MS           30U   /* Initial turn blanking before latching corner leg */
#define CORNER_TURN_MIN_MS       205U   /* Min CW turn at corner before Follow */
#define CORNER_DEADEND_MS        300U   /* Pure-white 90 deg CW -> '+' tip escape */
#define CORNER_TURN_MAX_MS       600U   /* Max corner CW turn before StepIn */

/* Drive speeds (%) and proportional steering gains */
#define SEEK_SPEED                74
#define ENTRY_SPEED               58
#define FOLLOW_SPEED              70
#define BACKOFF_SPEED            -68
#define TURN_SPEED                70
#define PIVOT_LEFT_SPEED          66
#define PIVOT_RIGHT_SPEED        -70
#define NIBBLE_SPEED              68
#define STEP_LEFT_SPEED           48
#define STEP_RIGHT_SPEED          68
#define STEP_FL_LEFT_SPEED        54
#define STEP_FL_RIGHT_SPEED       60
#define GAP_FAST_SPEED            74
#define GAP_SLOW_SPEED            42

#define CENTER_OFF_MIN_SPEED      38
#define CENTER_OFF_SLOWDOWN       14
#define FLANK_CORRECTION          16
#define CENTER_OFF_CORRECTION     30
#define FINE_TRIM_LIMIT            6
#define ADC_DEADBAND              30
#define ADC_PER_TRIM_STEP         26
#define GAP_ADC_DIFF_THRESH       35

#define FRONT_FLANKS         (TAPE_FL_MASK | TAPE_FR_MASK)
#define FRONT_CENTER_RIGHT   (TAPE_FC_MASK | TAPE_FR_MASK)

typedef enum {
    InitPSubState,
    Perim_Seek,
    Perim_EntryAdvance,
    Perim_BackOff,
    Perim_EntryTurnCW,
    Perim_EntryPivotCW,
    Perim_EntryStep,
    Perim_Follow,
    Perim_CornerTurnCW,
} SubPerimeterHSMState_t;

static const char *StateNames[] = {
	"InitPSubState",
	"Perim_Seek",
	"Perim_EntryAdvance",
	"Perim_BackOff",
	"Perim_EntryTurnCW",
	"Perim_EntryPivotCW",
	"Perim_EntryStep",
	"Perim_Follow",
	"Perim_CornerTurnCW",
};


/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static SubPerimeterHSMState_t CurrentState = InitPSubState;

static uint8_t  resumeMode        = FALSE;
static uint8_t  fromCorner        = FALSE;
static uint8_t  rearWasOnTape     = FALSE;
static uint8_t  phaseDone         = FALSE;
static uint8_t  nibbleOnly        = FALSE;
static uint8_t  stepSawFL         = FALSE;
static uint8_t  bridgingGap       = FALSE;
static uint8_t  wallAligned       = FALSE;
static uint8_t  sawCornerLeg      = FALSE;
static uint8_t  cornerPhase       = 0;
static uint8_t  lastFlank         = 0;

static uint32_t wallAlignedSince  = 0;
static uint32_t lastCenterSeenMs  = 0;

/* Stale-timeout guard state for PERIM_STATE_TIMER & PERIM_STEER_TIMER */
static uint8_t  stateTimerArmed   = FALSE;
static uint32_t stateTimerStartMs = 0;
static uint32_t stateTimerDelayMs = 0;

static uint8_t  steerTimerArmed   = FALSE;
static uint32_t steerTimerStartMs = 0;
static uint32_t steerTimerDelayMs = 0;

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

static int8_t ClampSpeed(int16_t speed)
{
    if (speed > 100) {
        return 100;
    }
    if (speed < -100) {
        return -100;
    }
    return (int8_t)speed;
}

static uint8_t IsWideFront(uint8_t front)
{
    return (uint8_t)((front & FRONT_FLANKS) == FRONT_FLANKS);
}

static uint8_t IsWallAlignedMask(uint8_t mask)
{
    uint8_t front = mask & TAPE_FRONT_MASK;
    return (uint8_t)(((front & TAPE_FC_MASK) != 0) &&
                     !IsWideFront(front) &&
                     ((mask & TAPE_RC_MASK) != 0));
}

static void ArmStateTimer(uint32_t delayMs)
{
    stateTimerStartMs = ES_Timer_GetTime();
    stateTimerDelayMs = delayMs;
    stateTimerArmed   = TRUE;
    ES_Timer_InitTimer(PERIM_STATE_TIMER, delayMs);
}

static void StopStateTimer(void)
{
    if (stateTimerArmed) {
        stateTimerArmed = FALSE;
        ES_Timer_StopTimer(PERIM_STATE_TIMER);
    }
}

static uint8_t TakeValidStateTimeout(void)
{
    uint32_t now = ES_Timer_GetTime();
    if (!stateTimerArmed || ((uint32_t)(now - stateTimerStartMs) < stateTimerDelayMs)) {
        return FALSE;
    }
    stateTimerArmed = FALSE;
    return TRUE;
}

static void ArmSteerTimer(uint32_t delayMs)
{
    steerTimerStartMs = ES_Timer_GetTime();
    steerTimerDelayMs = delayMs;
    steerTimerArmed   = TRUE;
    ES_Timer_InitTimer(PERIM_STEER_TIMER, delayMs);
}

static void StopSteerTimer(void)
{
    if (steerTimerArmed) {
        steerTimerArmed = FALSE;
        ES_Timer_StopTimer(PERIM_STEER_TIMER);
    }
}

static uint8_t TakeValidSteerTimeout(void)
{
    uint32_t now = ES_Timer_GetTime();
    if (!steerTimerArmed || ((uint32_t)(now - steerTimerStartMs) < steerTimerDelayMs)) {
        return FALSE;
    }
    steerTimerArmed = FALSE;
    return TRUE;
}

static int8_t FineTrim(void)
{
    int16_t left  = (int16_t)Sluggy_ReadTapeSensor(TAPE_FL_AD_PIN);
    int16_t right = (int16_t)Sluggy_ReadTapeSensor(TAPE_FR_AD_PIN);
#if TAPE_DARK_IS_HIGH
    int16_t difference = right - left;
#else
    int16_t difference = left - right;
#endif
    int16_t trim;

    if ((difference >= -ADC_DEADBAND) && (difference <= ADC_DEADBAND)) {
        return 0;
    }
    trim = difference / ADC_PER_TRIM_STEP;
    if (trim > FINE_TRIM_LIMIT) {
        return FINE_TRIM_LIMIT;
    }
    if (trim < -FINE_TRIM_LIMIT) {
        return -FINE_TRIM_LIMIT;
    }
    return (int8_t)trim;
}

static void UpdateLastFlank(uint8_t front)
{
    uint8_t flank = front & FRONT_FLANKS;

    if ((flank == TAPE_FL_MASK) || (flank == TAPE_FR_MASK)) {
        lastFlank = flank;
    }
}

static void DriveGapBridge(void)
{
    int16_t left  = (int16_t)Sluggy_ReadTapeSensor(TAPE_FL_AD_PIN);
    int16_t right = (int16_t)Sluggy_ReadTapeSensor(TAPE_FR_AD_PIN);
#if TAPE_DARK_IS_HIGH
    int16_t diff = right - left;
#else
    int16_t diff = left - right;
#endif

    if (diff > GAP_ADC_DIFF_THRESH) {
        Sluggy_Drive(GAP_FAST_SPEED, GAP_SLOW_SPEED);
    } else if (diff < -GAP_ADC_DIFF_THRESH) {
        Sluggy_Drive(GAP_SLOW_SPEED, GAP_FAST_SPEED);
    } else if (lastFlank == TAPE_FR_MASK) {
        Sluggy_Drive(GAP_FAST_SPEED, GAP_SLOW_SPEED);
    } else if (lastFlank == TAPE_FL_MASK) {
        Sluggy_Drive(GAP_SLOW_SPEED, GAP_FAST_SPEED);
    } else {
        Sluggy_Drive(STEP_FL_LEFT_SPEED, STEP_FL_RIGHT_SPEED);
    }
}

static void UpdateWallAlignment(uint8_t mask, uint32_t now)
{
    uint8_t front = mask & TAPE_FRONT_MASK;

    UpdateLastFlank(front);
    if (IsWallAlignedMask(mask)) {
        if (!wallAligned) {
            wallAligned      = TRUE;
            wallAlignedSince = now;
        }
    } else if ((front == 0) || IsWideFront(front) || ((mask & TAPE_RC_MASK) == 0)) {
        wallAligned = FALSE;
    }

    if ((front & TAPE_FC_MASK) != 0) {
        lastCenterSeenMs = now;
    }
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t SubPerimeter_Steer(uint8_t tapeMask, int8_t speed)
{
    uint8_t front = tapeMask & TAPE_FRONT_MASK;
    uint8_t flank = front & FRONT_FLANKS;
    int16_t baseSpeed = speed;
    int8_t  trim;

    UpdateLastFlank(front);
    if (!front || (flank == FRONT_FLANKS)) {
        Sluggy_StopMotors();
        return TRUE;
    }

    if (!flank) {
        trim = FineTrim();
    } else {
        trim = FLANK_CORRECTION;
        if (!(front & TAPE_FC_MASK)) {
            baseSpeed -= CENTER_OFF_SLOWDOWN;
            if ((speed > 0) && (baseSpeed < CENTER_OFF_MIN_SPEED)) {
                baseSpeed = CENTER_OFF_MIN_SPEED;
            }
            trim = CENTER_OFF_CORRECTION;
        }
        if (flank == TAPE_FL_MASK) {
            trim = (int8_t)(-trim);
        }
    }

    Sluggy_Drive(ClampSpeed(baseSpeed + trim), ClampSpeed(baseSpeed - trim));
    return FALSE;
}

uint8_t SubPerimeter_IsWallStable(void)
{
    if ((CurrentState != Perim_Follow) || bridgingGap || !wallAligned) {
        return FALSE;
    }
    if (!IsWallAlignedMask(Sluggy_GetCachedTapeMask())) {
        return FALSE;
    }
    return (uint8_t)((uint32_t)(ES_Timer_GetTime() - wallAlignedSince) >= WALL_LOCK_MS);
}

uint8_t SubPerimeter_CanEngageBanner(void)
{
    uint8_t front;

    if ((CurrentState != Perim_Follow) || bridgingGap) {
        return FALSE;
    }
    front = Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK;
    return (uint8_t)(((front & TAPE_FC_MASK) != 0) && !IsWideFront(front));
}

uint8_t InitSubPerimeterHSM(uint8_t resumeFollowing)
{
    ES_Event returnEvent;

    resumeMode      = (resumeFollowing != 0) ? TRUE : FALSE;
    fromCorner      = FALSE;
    rearWasOnTape   = FALSE;
    phaseDone       = FALSE;
    nibbleOnly      = FALSE;
    stepSawFL       = FALSE;
    bridgingGap     = FALSE;
    wallAligned     = FALSE;
    sawCornerLeg    = FALSE;
    cornerPhase     = 0;
    lastFlank       = 0;
    stateTimerArmed = FALSE;
    steerTimerArmed = FALSE;

    CurrentState = InitPSubState;
    returnEvent  = RunSubPerimeterHSM(INIT_EVENT);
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
            uint8_t mask  = Sluggy_GetCachedTapeMask();
            uint8_t front = mask & TAPE_FRONT_MASK;
            uint8_t wide  = IsWideFront(front);
            uint8_t rc    = (mask & TAPE_RC_MASK) != 0;

            wallAligned = FALSE;
            fromCorner  = FALSE;

            if (resumeMode) {
                if (wide) {
                    fromCorner = FALSE;
                    nextState  = Perim_BackOff;
                } else {
                    nextState  = Perim_Follow;
                }
            } else {
                if (((front & TAPE_FC_MASK) != 0) && !(front & TAPE_FR_MASK) && rc) {
                    nextState = Perim_Follow;
                } else if ((front & TAPE_FR_MASK) || wide || (front == TAPE_FC_MASK)) {
                    fromCorner = FALSE;
                    nextState  = Perim_BackOff;
                } else if (front == (TAPE_FL_MASK | TAPE_FC_MASK)) {
                    nibbleOnly = FALSE;
                    nextState  = Perim_EntryPivotCW;
                } else if (front == TAPE_FL_MASK) {
                    nextState = Perim_EntryAdvance;
                } else {
                    nextState = Perim_Seek;
                }
            }
            makeTransition      = TRUE;
            ThisEvent.EventType = ES_NO_EVENT;
        }
        break;

    case Perim_Seek:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            BannerChecker_ResetTowerLatch();
            wallAligned = FALSE;
            Sluggy_Drive(SEEK_SPEED, SEEK_SPEED);
            ArmStateTimer(SEEK_WATCHDOG_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint8_t mask  = (uint8_t)ThisEvent.EventParam;
            uint8_t front = mask & TAPE_FRONT_MASK;
            uint8_t wide  = IsWideFront(front);
            uint8_t rc    = (mask & TAPE_RC_MASK) != 0;

            if (((front & TAPE_FC_MASK) != 0) && !(front & TAPE_FR_MASK) && rc) {
                nextState      = Perim_Follow;
                makeTransition = TRUE;
            } else if ((front & TAPE_FR_MASK) || wide || (front == TAPE_FC_MASK)) {
                fromCorner     = FALSE;
                nextState      = Perim_BackOff;
                makeTransition = TRUE;
            } else if (front == (TAPE_FL_MASK | TAPE_FC_MASK)) {
                nibbleOnly     = FALSE;
                nextState      = Perim_EntryPivotCW;
                makeTransition = TRUE;
            } else if (front == TAPE_FL_MASK) {
                nextState      = Perim_EntryAdvance;
                makeTransition = TRUE;
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == PERIM_STATE_TIMER) {
                if (TakeValidStateTimeout()) {
                    nextState      = Perim_CornerTurnCW;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                TakeValidSteerTimeout();
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            StopStateTimer();
            break;

        default:
            break;
        }
        break;

    case Perim_EntryAdvance:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            Sluggy_Drive(ENTRY_SPEED, ENTRY_SPEED);
            ArmStateTimer(ENTRY_ADVANCE_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint8_t mask  = (uint8_t)ThisEvent.EventParam;
            uint8_t front = mask & TAPE_FRONT_MASK;
            uint8_t wide  = IsWideFront(front);
            uint8_t rc    = (mask & TAPE_RC_MASK) != 0;

            if (((front & TAPE_FC_MASK) != 0) && !(front & TAPE_FR_MASK) && rc) {
                nextState      = Perim_Follow;
                makeTransition = TRUE;
            } else if ((front & TAPE_FR_MASK) || wide || (front == TAPE_FC_MASK)) {
                fromCorner     = FALSE;
                nextState      = Perim_BackOff;
                makeTransition = TRUE;
            } else if (front == (TAPE_FL_MASK | TAPE_FC_MASK)) {
                nibbleOnly     = FALSE;
                nextState      = Perim_EntryPivotCW;
                makeTransition = TRUE;
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == PERIM_STATE_TIMER) {
                if (TakeValidStateTimeout()) {
                    uint8_t mask  = Sluggy_GetCachedTapeMask();
                    uint8_t front = mask & TAPE_FRONT_MASK;
                    uint8_t wide  = IsWideFront(front);
                    uint8_t rc    = (mask & TAPE_RC_MASK) != 0;

                    if (((front & TAPE_FC_MASK) != 0) && !(front & TAPE_FR_MASK) && rc) {
                        nextState = Perim_Follow;
                    } else if ((front & TAPE_FR_MASK) || wide || (front == TAPE_FC_MASK)) {
                        fromCorner = FALSE;
                        nextState  = Perim_BackOff;
                    } else if (front == (TAPE_FL_MASK | TAPE_FC_MASK)) {
                        nibbleOnly = FALSE;
                        nextState  = Perim_EntryPivotCW;
                    } else if (front == TAPE_FL_MASK) {
                        nextState = Perim_Follow;
                    } else {
                        nextState = Perim_Seek;
                    }
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                TakeValidSteerTimeout();
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            StopStateTimer();
            break;

        default:
            break;
        }
        break;

    case Perim_BackOff:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            BannerChecker_ResetTowerLatch();
            wallAligned   = FALSE;
            rearWasOnTape = (Sluggy_GetCachedTapeMask() & TAPE_RC_MASK) != 0;
            Sluggy_Drive(BACKOFF_SPEED, BACKOFF_SPEED);
            ArmStateTimer(fromCorner ? CORNER_BACKOFF_MS : ENTRY_BACKOFF_MS);
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint8_t rc = (ThisEvent.EventParam & TAPE_RC_MASK) != 0;

            if (!fromCorner && rc && !rearWasOnTape) {
                nextState      = Perim_EntryTurnCW;
                makeTransition = TRUE;
            }
            rearWasOnTape       = rc;
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == PERIM_STATE_TIMER) {
                if (TakeValidStateTimeout()) {
                    nextState      = fromCorner ? Perim_CornerTurnCW : Perim_EntryTurnCW;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                TakeValidSteerTimeout();
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            StopStateTimer();
            break;

        default:
            break;
        }
        break;

    case Perim_EntryTurnCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            BannerChecker_ResetTowerLatch();
            phaseDone = FALSE;
            Sluggy_Drive(TURN_SPEED, -TURN_SPEED);
            ArmStateTimer(ENTRY_TURN_MIN_MS);
            StopSteerTimer();
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint8_t front = (uint8_t)ThisEvent.EventParam & TAPE_FRONT_MASK;

            if (phaseDone) {
                if (front == 0) {
                    if (!steerTimerArmed) {
                        ArmSteerTimer(CLEAR_DWELL_MS);
                    }
                } else {
                    StopSteerTimer();
                }
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == PERIM_STATE_TIMER) {
                if (TakeValidStateTimeout()) {
                    if (!phaseDone) {
                        phaseDone = TRUE;
                        ArmStateTimer(ENTRY_TURN_MAX_MS - ENTRY_TURN_MIN_MS);
                        if ((Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK) == 0) {
                            ArmSteerTimer(CLEAR_DWELL_MS);
                        }
                    } else {
                        nextState      = Perim_EntryStep;
                        makeTransition = TRUE;
                    }
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                if (TakeValidSteerTimeout() && phaseDone &&
                    ((Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK) == 0)) {
                    nextState      = Perim_EntryStep;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            StopStateTimer();
            StopSteerTimer();
            break;

        default:
            break;
        }
        break;

    case Perim_EntryPivotCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            phaseDone = FALSE;
            if (nibbleOnly) {
                Sluggy_Drive(NIBBLE_SPEED, -NIBBLE_SPEED);
                ArmStateTimer(ENTRY_NIBBLE_CW_MS);
            } else {
                Sluggy_Drive(PIVOT_LEFT_SPEED, PIVOT_RIGHT_SPEED);
                ArmStateTimer(ENTRY_PIVOT_MIN_MS);
            }
            StopSteerTimer();
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint8_t front = (uint8_t)ThisEvent.EventParam & TAPE_FRONT_MASK;

            if (nibbleOnly) {
                if (IsWideFront(front)) {
                    nibbleOnly     = FALSE;
                    fromCorner     = FALSE;
                    nextState      = Perim_BackOff;
                    makeTransition = TRUE;
                }
            } else if (phaseDone) {
                if ((front & FRONT_CENTER_RIGHT) == 0) {
                    if (!steerTimerArmed) {
                        ArmSteerTimer(CLEAR_DWELL_MS);
                    }
                } else {
                    StopSteerTimer();
                }
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == PERIM_STATE_TIMER) {
                if (TakeValidStateTimeout()) {
                    if (nibbleOnly) {
                        uint8_t front = Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK;

                        nibbleOnly = FALSE;
                        if (IsWideFront(front)) {
                            fromCorner = FALSE;
                            nextState  = Perim_BackOff;
                        } else {
                            nextState  = Perim_Follow;
                        }
                        makeTransition = TRUE;
                    } else if (!phaseDone) {
                        phaseDone = TRUE;
                        ArmStateTimer(ENTRY_PIVOT_MAX_MS - ENTRY_PIVOT_MIN_MS);
                        if ((Sluggy_GetCachedTapeMask() & FRONT_CENTER_RIGHT) == 0) {
                            ArmSteerTimer(CLEAR_DWELL_MS);
                        }
                    } else {
                        nextState      = Perim_EntryStep;
                        makeTransition = TRUE;
                    }
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                if (TakeValidSteerTimeout() && !nibbleOnly && phaseDone &&
                    ((Sluggy_GetCachedTapeMask() & FRONT_CENTER_RIGHT) == 0)) {
                    nextState      = Perim_EntryStep;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            nibbleOnly = FALSE;
            StopStateTimer();
            StopSteerTimer();
            break;

        default:
            break;
        }
        break;

    case Perim_EntryStep:
        switch (ThisEvent.EventType) {
        case ES_ENTRY: {
            uint8_t front = Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK;

            stepSawFL = (front == TAPE_FL_MASK);
            if (stepSawFL) {
                UpdateLastFlank(front);
                Sluggy_Drive(STEP_FL_LEFT_SPEED, STEP_FL_RIGHT_SPEED);
                ArmSteerTimer(STEP_FL_HANDOFF_MS);
            } else {
                Sluggy_Drive(STEP_LEFT_SPEED, STEP_RIGHT_SPEED);
                StopSteerTimer();
            }
            ArmStateTimer(ENTRY_STEP_MAX_MS);
            break;
        }

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint8_t mask  = (uint8_t)ThisEvent.EventParam;
            uint8_t front = mask & TAPE_FRONT_MASK;
            uint8_t wide  = IsWideFront(front);

            if (wide) {
                fromCorner     = FALSE;
                nextState      = Perim_BackOff;
                makeTransition = TRUE;
            } else if ((front & TAPE_FR_MASK) != 0) {
                nibbleOnly     = FALSE;
                nextState      = Perim_EntryPivotCW;
                makeTransition = TRUE;
            } else if ((front & TAPE_FC_MASK) != 0) {
                if ((mask & TAPE_RC_MASK) != 0) {
                    nextState = Perim_Follow;
                } else {
                    nibbleOnly = TRUE;
                    nextState  = Perim_EntryPivotCW;
                }
                makeTransition = TRUE;
            } else if (front == TAPE_FL_MASK) {
                UpdateLastFlank(front);
                Sluggy_Drive(STEP_FL_LEFT_SPEED, STEP_FL_RIGHT_SPEED);
                if (!stepSawFL) {
                    stepSawFL = TRUE;
                    ArmSteerTimer(STEP_FL_HANDOFF_MS);
                }
            } else {
                if (stepSawFL) {
                    fromCorner     = TRUE;
                    nextState      = Perim_BackOff;
                    makeTransition = TRUE;
                } else {
                    Sluggy_Drive(STEP_LEFT_SPEED, STEP_RIGHT_SPEED);
                }
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                if (TakeValidSteerTimeout() &&
                    ((Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK) == TAPE_FL_MASK)) {
                    nextState      = Perim_Follow;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == PERIM_STATE_TIMER) {
                if (TakeValidStateTimeout()) {
                    nextState      = Perim_Seek;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            StopStateTimer();
            StopSteerTimer();
            break;

        default:
            break;
        }
        break;

    case Perim_Follow:
        switch (ThisEvent.EventType) {
        case ES_ENTRY: {
            uint32_t now   = ES_Timer_GetTime();
            uint8_t  mask  = Sluggy_GetCachedTapeMask();
            uint8_t  front = mask & TAPE_FRONT_MASK;

            lastCenterSeenMs = now;
            UpdateWallAlignment(mask, now);

            if (front == 0) {
                bridgingGap = TRUE;
                wallAligned = FALSE;
                DriveGapBridge();
                ArmStateTimer((mask & TAPE_RC_MASK) ? BRIDGE_GAP_RC_MS : BRIDGE_GAP_MS);
                ArmSteerTimer(FOLLOW_TRIM_MS);
            } else {
                bridgingGap = FALSE;
                StopStateTimer();
                SubPerimeter_Steer(mask, (mask & TAPE_RC_MASK) ? FOLLOW_SPEED : ENTRY_SPEED);
                ArmSteerTimer(FOLLOW_TRIM_MS);
            }
            break;
        }

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint32_t now   = ES_Timer_GetTime();
            uint8_t  mask  = (uint8_t)ThisEvent.EventParam;
            uint8_t  front = mask & TAPE_FRONT_MASK;
            uint8_t  wide  = IsWideFront(front);

            UpdateWallAlignment(mask, now);

            if (wide) {
                fromCorner     = FALSE;
                nextState      = Perim_BackOff;
                makeTransition = TRUE;
            } else if (front == 0) {
                if (!bridgingGap) {
                    bridgingGap = TRUE;
                    DriveGapBridge();
                    ArmStateTimer((mask & TAPE_RC_MASK) ? BRIDGE_GAP_RC_MS : BRIDGE_GAP_MS);
                }
                if (!steerTimerArmed) {
                    ArmSteerTimer(FOLLOW_TRIM_MS);
                }
            } else {
                if (bridgingGap) {
                    bridgingGap = FALSE;
                    StopStateTimer();
                }
                SubPerimeter_Steer(mask, (mask & TAPE_RC_MASK) ? FOLLOW_SPEED : ENTRY_SPEED);
                if (!steerTimerArmed) {
                    ArmSteerTimer(FOLLOW_TRIM_MS);
                }
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == PERIM_STATE_TIMER) {
                if (TakeValidStateTimeout()) {
                    fromCorner     = TRUE;
                    nextState      = Perim_BackOff;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                if (TakeValidSteerTimeout()) {
                    uint32_t now   = ES_Timer_GetTime();
                    uint8_t  mask  = Sluggy_GetCachedTapeMask();
                    uint8_t  front = mask & TAPE_FRONT_MASK;

                    UpdateWallAlignment(mask, now);

                    if (bridgingGap && (front == 0)) {
                        DriveGapBridge();
                        ArmSteerTimer(FOLLOW_TRIM_MS);
                    } else if (!bridgingGap && (front != 0) && !IsWideFront(front)) {
                        if (((front & TAPE_FC_MASK) == 0) &&
                            ((uint32_t)(now - lastCenterSeenMs) >= FLANK_STUCK_MAX_MS)) {
                            if (front == TAPE_FR_MASK) {
                                nibbleOnly = FALSE;
                                nextState  = Perim_EntryPivotCW;
                            } else {
                                fromCorner = FALSE;
                                nextState  = Perim_BackOff;
                            }
                            makeTransition = TRUE;
                        } else {
                            SubPerimeter_Steer(mask, (mask & TAPE_RC_MASK) ? FOLLOW_SPEED : ENTRY_SPEED);
                            ArmSteerTimer(FOLLOW_TRIM_MS);
                        }
                    }
                }
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            bridgingGap = FALSE;
            wallAligned = FALSE;
            StopStateTimer();
            StopSteerTimer();
            break;

        default:
            break;
        }
        break;

    case Perim_CornerTurnCW:
        switch (ThisEvent.EventType) {
        case ES_ENTRY:
            BannerChecker_ResetTowerLatch();
            sawCornerLeg = FALSE;
            cornerPhase  = 0;
            Sluggy_Drive(TURN_SPEED, -TURN_SPEED);
            ArmStateTimer(CORNER_BLANK_MS);
            StopSteerTimer();
            break;

        case TAPE_DETECTED:
        case TAPE_CLEARED: {
            uint8_t front = (uint8_t)ThisEvent.EventParam & TAPE_FRONT_MASK;
            uint8_t wide  = IsWideFront(front);

            UpdateLastFlank(front);
            if (cornerPhase >= 1) {
                if (front != 0) {
                    sawCornerLeg = TRUE;
                    StopSteerTimer();
                    if ((cornerPhase >= 2) && !wide &&
                        ((front == TAPE_FC_MASK) || (front == (TAPE_FL_MASK | TAPE_FC_MASK)))) {
                        nextState      = Perim_Follow;
                        makeTransition = TRUE;
                    }
                } else {
                    if ((cornerPhase >= 2) && sawCornerLeg && !steerTimerArmed) {
                        ArmSteerTimer(CLEAR_DWELL_MS);
                    }
                }
            }
            ThisEvent.EventType = ES_NO_EVENT;
            break;
        }

        case ES_TIMEOUT:
            if (ThisEvent.EventParam == PERIM_STATE_TIMER) {
                if (TakeValidStateTimeout()) {
                    uint8_t front = Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK;
                    uint8_t wide  = IsWideFront(front);

                    if (cornerPhase == 0) {
                        cornerPhase  = 1;
                        sawCornerLeg = (front != 0);
                        ArmStateTimer(CORNER_TURN_MIN_MS - CORNER_BLANK_MS);
                    } else if (cornerPhase == 1) {
                        cornerPhase = 2;
                        if (front != 0) {
                            sawCornerLeg = TRUE;
                        }
                        if (!wide &&
                            ((front == TAPE_FC_MASK) || (front == (TAPE_FL_MASK | TAPE_FC_MASK)))) {
                            nextState      = Perim_Follow;
                            makeTransition = TRUE;
                        } else {
                            ArmStateTimer(CORNER_DEADEND_MS - CORNER_TURN_MIN_MS);
                            if (sawCornerLeg && (front == 0)) {
                                ArmSteerTimer(CLEAR_DWELL_MS);
                            }
                        }
                    } else if (cornerPhase == 2) {
                        if (!sawCornerLeg && (front == 0)) {
                            nextState      = Perim_Seek;
                            makeTransition = TRUE;
                        } else {
                            sawCornerLeg = TRUE;
                            cornerPhase  = 3;
                            ArmStateTimer(CORNER_TURN_MAX_MS - CORNER_DEADEND_MS);
                            if ((front == 0) && !steerTimerArmed) {
                                ArmSteerTimer(CLEAR_DWELL_MS);
                            }
                        }
                    } else {
                        nextState      = Perim_EntryStep;
                        makeTransition = TRUE;
                    }
                }
                ThisEvent.EventType = ES_NO_EVENT;
            } else if (ThisEvent.EventParam == PERIM_STEER_TIMER) {
                if (TakeValidSteerTimeout() &&
                    (cornerPhase >= 2) && sawCornerLeg &&
                    ((Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK) == 0)) {
                    nextState      = Perim_EntryStep;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case ES_EXIT:
            StopStateTimer();
            StopSteerTimer();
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
