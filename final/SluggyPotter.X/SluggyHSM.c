/****************************************************************************
 * File:   SluggyHSM.c
 * Description:
 *   Top-level Hierarchical State Machine for Sluggy Potter and the
 *   Philosopher's Slime (ECE-118 Final Project).
 *
 *   Autonomous Game Loop:
 *     1. OpponentStrikeState (SubOpponentHSM):
 *        Immediately off the center start, performs a 360-deg peak-bisect
 *        lock on the 2 kHz beacon (Z-07 + V-4 ADC) and fires a 3-ball burst.
 *     2. PerimeterSearchState (SubPerimeterHSM):
 *        Drives to the 80" x 80" outer boundary (escaping the 36" center '+'
 *        cross automatically) and follows Clockwise (CW) so the left-facing
 *        shooter + V-8 banner sensor squarely sweep past every Slime Tower.
 *     3. EngageTowerState (SubTowerHSM):
 *        Triggered by TOWER_BODY_SEEN (when wall-stable & !HAS_TRACK_WIRE) or
 *        TRACK_WIRE_FOUND (when HAS_TRACK_WIRE). Backs up, crawls slowly onto
 *        the dark vertical banner notch, brakes, fires 2 balls, and drives ~18"
 *        past the tower to score at least 2 distinct Slime Towers.
 *     4. AvoidanceState (SubAvoidanceHSM):
 *        Breaks contact from any bumper collision within COLLISION_WATCHDOG_MS
 *        (3.0 s < 5.0 s rule) via inward-arc bypass.
 ****************************************************************************/

#include <stdio.h>
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "LED.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SluggyHSM.h"
#include "SubOpponentHSM.h"
#include "SubPerimeterHSM.h"
#include "SubTowerHSM.h"
#include "SubAvoidanceHSM.h"

#ifdef HSM_KEYBOARD_CONTROL
#include "serial.h"
#define HSM_KEYBOARD_POLL_MS  50
#endif

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define MATCH_DURATION_MS           120000  /* 2-minute competition round */
#define COLLISION_WATCHDOG_MS       3000    /* Well inside 5-second rule */
#define MAX_AMMO_BALLS              10      /* Serpentine magazine capacity */
#define MIN_OPPONENT_VOLLEYS        1       /* At least 1 opponent burst (3 balls) */
#define MIN_TOWER_VOLLEYS           2       /* At least 2 distinct slime towers */

typedef enum {
    InitPState,
    OpponentStrikeState,
    PerimeterSearchState,
    EngageTowerState,
    AvoidanceState,
    DoneState,
} SluggyHSMState_t;

static const char *StateNames[] = {
	"InitPState",
	"OpponentStrikeState",
	"PerimeterSearchState",
	"EngageTowerState",
	"AvoidanceState",
	"DoneState",
};


/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static SluggyHSMState_t CurrentState = InitPState;
static uint8_t MyPriority;

static uint8_t opponentVolleys = 0;
static uint8_t towerVolleys    = 0;
static uint8_t ballsRemaining  = MAX_AMMO_BALLS;
#if defined(HSM_KEYBOARD_CONTROL) && !defined(BENCH_TEST_LANE_TOWER)
static uint8_t matchExpired;
#endif

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

#ifndef BENCH_TEST_LANE_TOWER
static uint8_t BothTasksAttempted(void)
{
    return (opponentVolleys >= MIN_OPPONENT_VOLLEYS) &&
           (towerVolleys >= MIN_TOWER_VOLLEYS);
}
#endif

static uint8_t HandleBumpInActiveState(uint16_t bumpMask)
{
#ifdef BENCH_TEST_LANE_TOWER
    if (Sluggy_IsBackingUp()) {
        printf("[%lu ms] BUMP_PRESSED (0x%02X) -> IGNORED (backing up)\r\n",
                (unsigned long)ES_Timer_GetTime(), (unsigned int)bumpMask);
        return FALSE;
    }
    printf("[%lu ms] BUMP_PRESSED (0x%02X) -> AvoidanceState\r\n",
            (unsigned long)ES_Timer_GetTime(), (unsigned int)bumpMask);
#endif
    SubAvoidance_SetTrigger(AVOID_REASON_BUMP, bumpMask);
    return TRUE;
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitSluggyHSM(uint8_t Priority)
{
    MyPriority   = Priority;
    CurrentState = InitPState;

#ifdef HSM_KEYBOARD_CONTROL
    printf("HSM keys: 0 stop, 1 perimeter, 2 tower, 3 opponent, 4 avoidance\r\n");
#elif defined(BENCH_TEST_LANE_TOWER)
    printf("\r\n================================================================\r\n");
    printf("  SLUGGY POTTER: LANE-KEEP + TOWER TEST MODE ACTIVE\r\n");
    printf("  - Starts directly in PerimeterSearchState (skips OpponentStrike)\r\n");
    printf("  - Continuous run (no 120 s match timer / ammo DoneState cutoff)\r\n");
    printf("  - Bumpers logged on LED_BANK1 + serial;\r\n");
    printf("    Forward -> AvoidanceState | Backing Up -> Wheels IGNORE bumps\r\n");
    printf("================================================================\r\n");
#endif

    if (ES_PostToService(MyPriority, INIT_EVENT) == TRUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

uint8_t PostSluggyHSM(ES_Event ThisEvent)
{
    return ES_PostToService(MyPriority, ThisEvent);
}

ES_Event RunSluggyHSM(ES_Event ThisEvent)
{
    uint8_t makeTransition = FALSE;
    SluggyHSMState_t nextState = CurrentState;

    ES_Tattle();

#ifdef HSM_KEYBOARD_CONTROL
    if (ThisEvent.EventType == ES_TIMEOUT &&
        ThisEvent.EventParam == HSM_KEYBOARD_TIMER) {
        ES_Timer_InitTimer(HSM_KEYBOARD_TIMER, HSM_KEYBOARD_POLL_MS);
        if (!IsReceiveEmpty()) {
            switch (GetChar()) {
            case '0':
                nextState = DoneState;
                break;
            case '1':
                nextState = PerimeterSearchState;
                break;
            case '2':
                nextState = EngageTowerState;
                break;
            case '3':
                nextState = OpponentStrikeState;
                break;
            case '4':
                SubAvoidance_SetTrigger(AVOID_REASON_BUMP, BUMP_FRONT_MASK);
                nextState = AvoidanceState;
                break;
            default:
                break;
            }
        }
#ifndef BENCH_TEST_LANE_TOWER
        if ((matchExpired || ballsRemaining == 0) && nextState != DoneState) {
            nextState = CurrentState;
        }
#endif
        if (nextState != CurrentState) {
            printf("HSM keyboard: %s -> %s\r\n",
                   StateNames[CurrentState], StateNames[nextState]);
            makeTransition = TRUE;
        }
        ThisEvent.EventType = ES_NO_EVENT;
    } else
#endif

#ifndef BENCH_TEST_LANE_TOWER
    // Global 2-minute competition round timeout check
    if ((CurrentState != InitPState) &&
        (ThisEvent.EventType == ES_TIMEOUT) && (ThisEvent.EventParam == MATCH_TIMER)) {
#ifdef HSM_KEYBOARD_CONTROL
        matchExpired = TRUE;
#endif
        nextState = DoneState;
        makeTransition = (CurrentState != DoneState);
        ThisEvent.EventType = ES_NO_EVENT;
    } else
#endif
    {
        switch (CurrentState) {
        case InitPState:
            if (ThisEvent.EventType == ES_INIT) {
                opponentVolleys = 0;
                towerVolleys    = 0;
                ballsRemaining  = MAX_AMMO_BALLS;

#ifdef HSM_KEYBOARD_CONTROL
                ES_Timer_InitTimer(HSM_KEYBOARD_TIMER, HSM_KEYBOARD_POLL_MS);
#endif
#ifdef BENCH_TEST_LANE_TOWER
                // Lane-Keep + Tower test mode skips OpponentStrikeState and runs continuously
                nextState = PerimeterSearchState;
#else
#ifdef HSM_KEYBOARD_CONTROL
                matchExpired = FALSE;
#endif
                ES_Timer_InitTimer(MATCH_TIMER, MATCH_DURATION_MS);

                // Start in center with unobstructed 360-deg opponent lock
                nextState = OpponentStrikeState;
#endif
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case OpponentStrikeState:
            if (ThisEvent.EventType == ES_ENTRY) {
                Sluggy_SetLEDs(LED_BANK3, 0x01);
                InitSubOpponentHSM();
            } else {
                ThisEvent = RunSubOpponentHSM(ThisEvent);

                switch (ThisEvent.EventType) {
                case BUMP_PRESSED:
                    SubAvoidance_SetTrigger(AVOID_REASON_BUMP, ThisEvent.EventParam);
                    nextState = AvoidanceState;
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case SHOT_FIRED:
                    if (ballsRemaining > 0) {
                        ballsRemaining--;
                    }
                    if (ballsRemaining == 0) {
                        nextState = DoneState;
                        makeTransition = TRUE;
                    }
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case VOLLEY_COMPLETE:
                    opponentVolleys++;
                    nextState = (ballsRemaining == 0) ? DoneState : PerimeterSearchState;
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case ES_TIMEOUT:
                    if (ThisEvent.EventParam == NAV_TIMER) {
                        // Scan timed out -> move to perimeter search for Slime Towers
                        nextState = PerimeterSearchState;
                        makeTransition = TRUE;
                        ThisEvent.EventType = ES_NO_EVENT;
                    }
                    break;

                case ES_EXIT:
                    Sluggy_SetLauncherPower(0);
                    Sluggy_SetFeederServo(GATE_HOLD_US);
                    Sluggy_StopMotors();
                    break;

                default:
                    break;
                }
            }
            break;

        case PerimeterSearchState:
            if (ThisEvent.EventType == ES_ENTRY) {
                Sluggy_SetLEDs(LED_BANK3, 0x02);
                InitSubPerimeterHSM();
            } else {
                ThisEvent = RunSubPerimeterHSM(ThisEvent);

                switch (ThisEvent.EventType) {
                case ES_TIMEOUT:
                    if (ThisEvent.EventParam == NAV_TIMER) {
                        printf("HSM: front tape search timed out; stopping\r\n");
                        nextState = DoneState;
                        makeTransition = TRUE;
                        ThisEvent.EventType = ES_NO_EVENT;
                    }
                    break;

                case BUMP_PRESSED:
                    if (HandleBumpInActiveState(ThisEvent.EventParam)) {
                        nextState = AvoidanceState;
                        makeTransition = TRUE;
                    }
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

#if !HAS_TRACK_WIRE
                case TOWER_BODY_SEEN:
                case BANNER_FOUND:
#ifdef BENCH_TEST_LANE_TOWER
                    if (SubPerimeter_IsWallStable()) {
                        nextState = EngageTowerState;
                        makeTransition = TRUE;
                    }
#else
                    if (SubPerimeter_IsWallStable() && (ballsRemaining > 0) &&
                        ((towerVolleys < MIN_TOWER_VOLLEYS) || BothTasksAttempted())) {
                        nextState = EngageTowerState;
                        makeTransition = TRUE;
                    }
#endif
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;
#else
                case TRACK_WIRE_FOUND:
#ifdef BENCH_TEST_LANE_TOWER
                    nextState = EngageTowerState;
                    makeTransition = TRUE;
#else
                    if ((ballsRemaining > 0) &&
                        ((towerVolleys < MIN_TOWER_VOLLEYS) || BothTasksAttempted())) {
                        nextState = EngageTowerState;
                        makeTransition = TRUE;
                    }
#endif
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;
#endif

                case ES_EXIT:
                    Sluggy_StopMotors();
                    break;

                default:
                    break;
                }
            }
            break;

        case EngageTowerState:
            if (ThisEvent.EventType == ES_ENTRY) {
                Sluggy_SetLEDs(LED_BANK3, 0x04);
                InitSubTowerHSM();
            } else {
                ThisEvent = RunSubTowerHSM(ThisEvent);

                switch (ThisEvent.EventType) {
                case BUMP_PRESSED:
                    if (HandleBumpInActiveState(ThisEvent.EventParam)) {
                        nextState = AvoidanceState;
                        makeTransition = TRUE;
                    }
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case SHOT_FIRED:
#ifdef BENCH_TEST_LANE_TOWER
                    printf("[%lu ms] TEST SHOT_FIRED (tower=%u, param=%u)\r\n",
                            (unsigned long)ES_Timer_GetTime(),
                            (unsigned int)(towerVolleys + 1U),
                            (unsigned int)ThisEvent.EventParam);
#else
                    if (ballsRemaining > 0) {
                        ballsRemaining--;
                    }
                    if (ballsRemaining == 0) {
                        nextState = DoneState;
                        makeTransition = TRUE;
                    }
#endif
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case VOLLEY_COMPLETE:
                    towerVolleys++;
#ifdef BENCH_TEST_LANE_TOWER
                    printf("[%lu ms] TEST VOLLEY_COMPLETE (towers=%u) -> PerimeterSearchState\r\n",
                            (unsigned long)ES_Timer_GetTime(),
                            (unsigned int)towerVolleys);
                    nextState = PerimeterSearchState;
#else
                    if (ballsRemaining == 0) {
                        nextState = DoneState;
                    } else if (opponentVolleys == 0) {
                        nextState = OpponentStrikeState;
                    } else {
                        nextState = PerimeterSearchState;
                    }
#endif
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case ES_TIMEOUT:
                    if (ThisEvent.EventParam == NAV_TIMER) {
                        nextState = PerimeterSearchState;
                        makeTransition = TRUE;
                        ThisEvent.EventType = ES_NO_EVENT;
                    }
                    break;

                case ES_EXIT:
                    Sluggy_SetLauncherPower(0);
                    Sluggy_SetFeederServo(GATE_HOLD_US);
                    Sluggy_StopMotors();
                    break;

                default:
                    break;
                }
            }
            break;

        case AvoidanceState:
            if (ThisEvent.EventType == ES_ENTRY) {
                Sluggy_SetLEDs(LED_BANK3, 0x08);
                ES_Timer_InitTimer(COLLISION_TIMER, COLLISION_WATCHDOG_MS);
                InitSubAvoidanceHSM();
            } else {
                ThisEvent = RunSubAvoidanceHSM(ThisEvent);

                switch (ThisEvent.EventType) {
#ifdef BENCH_TEST_LANE_TOWER
                case BUMP_PRESSED:
                    printf("[%lu ms] BUMP_PRESSED (0x%02X) -> IGNORED (in AvoidanceState)\r\n",
                            (unsigned long)ES_Timer_GetTime(),
                            (unsigned int)ThisEvent.EventParam);
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;
#endif

                case ES_TIMEOUT:
                    if ((ThisEvent.EventParam == NAV_TIMER) ||
                        (ThisEvent.EventParam == COLLISION_TIMER)) {
                        nextState = PerimeterSearchState;
                        makeTransition = TRUE;
                        ThisEvent.EventType = ES_NO_EVENT;
                    }
                    break;

                case TAPE_DETECTED:
                    // Bubbled up from Avoid_ArcBypass when front hits perimeter tape
                    nextState = PerimeterSearchState;
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case ES_EXIT:
                    ES_Timer_StopTimer(COLLISION_TIMER);
                    Sluggy_StopMotors();
                    break;

                default:
                    break;
                }
            }
            break;

        case DoneState:
            switch (ThisEvent.EventType) {
            case ES_ENTRY:
                Sluggy_StopMotors();
                Sluggy_SetLauncherPower(0);
                Sluggy_SetFeederServo(GATE_HOLD_US);
                Sluggy_SetLEDs(LED_BANK3, 0x0F);
                break;

            default:
                ThisEvent.EventType = ES_NO_EVENT;
                break;
            }
            break;

        default:
            break;
        }
    }

    if (makeTransition == TRUE) {
        RunSluggyHSM(EXIT_EVENT);
        CurrentState = nextState;
        RunSluggyHSM(ENTRY_EVENT);
    }

    ES_Tail();
    return ThisEvent;
}
