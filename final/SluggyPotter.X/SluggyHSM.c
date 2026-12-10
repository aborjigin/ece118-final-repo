/****************************************************************************
 * File:   SluggyHSM.c
 * Description:
 *   Top-level Hierarchical State Machine for Sluggy Potter and the
 *   Philosopher's Slime (ECE-118 Final Project).
 *
 *   Autonomous Game Loop:
 *     1. OpponentStrikeState (SubOpponentHSM):
 *        Immediately off the center start, performs a 360-deg spin lock on
 *        the 2 kHz beacon (Z-07), executes a 90-deg CCW hybrid approach with
 *        front tape & front bumper backoff guards, CW re-locks, and fires
 *        a 2-ball burst.
 *     2. PerimeterSearchState (SubPerimeterHSM):
 *        Drives to the 80" x 80" outer boundary (escaping the 36" center '+'
 *        cross automatically) and follows Clockwise (CW) so the left-facing
 *        shooter and V-4 banner sensor sweep past the Slime Towers.
 *     3. EngageTowerState (SubTowerHSM):
 *        Crawls toward the stripe after body detection or a track wire hit.
 *        A confirmed banner stops the drive and starts the shooter, then
 *        returns to the tape. At 100 s, if the robot is on the tape it turns
 *        CW for 2 s and drives forward for 2 s, then searches for the opponent.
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

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define MATCH_DURATION_MS           120000  /* 2-minute competition round */
#define OPP_RETRY_MS                100000  /* Second opponent search, 20 s before the end */
#define STARTUP_SETTLE_MS           300     /* Switch-flip hand-clear delay before scan */
#define COLLISION_WATCHDOG_MS       3000    /* Well inside 5-second rule */
#define MAX_AMMO_BALLS              10      /* Serpentine magazine capacity */
#define OPP_RETRY_TIMER             BEACON_SAMPLE_TIMER
#define LEAVE_TAPE_TURN_MS          2000    /* CW spin before the second opponent search */
#define LEAVE_TAPE_DRIVE_MS         2000    /* Forward drive to get off the tape */
#define LEAVE_TAPE_TURN_SPEED       70
#define LEAVE_TAPE_DRIVE_SPEED      70

typedef enum {
    InitPState,
    StartupSettleState,
    LeaveTapeForOpponentState,
    OpponentStrikeState,
    PerimeterSearchState,
    EngageTowerState,
    AvoidanceState,
    DoneState,
} SluggyHSMState_t;

static const char *StateNames[] = {
	"InitPState",
	"StartupSettleState",
	"LeaveTapeForOpponentState",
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
static uint8_t avoidFromOpponent = FALSE;
static uint8_t resumePerimeterAfterTower = FALSE;
static uint8_t opponentFromBeaconEdge    = FALSE;
#ifndef BENCH_TEST_LANE_TOWER
static uint8_t opponentRetryPending = FALSE;
static uint8_t leaveTapePhase = 0;

static uint8_t FrontIsOnTape(void)
{
    return (uint8_t)((Sluggy_GetCachedTapeMask() & TAPE_FRONT_MASK) != 0);
}

static SluggyHSMState_t StateForSecondOpponent(void)
{
    opponentFromBeaconEdge    = FALSE;
    resumePerimeterAfterTower = FALSE;
    if (FrontIsOnTape()) {
        opponentRetryPending = TRUE;
        return LeaveTapeForOpponentState;
    }
    opponentRetryPending = FALSE;
    return OpponentStrikeState;
}
#endif

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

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

#ifdef BENCH_TEST_LANE_TOWER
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

#ifndef BENCH_TEST_LANE_TOWER
    // Global 2-minute competition round timeout check
    if ((CurrentState != InitPState) && (CurrentState != DoneState) &&
        (ThisEvent.EventType == ES_TIMEOUT) && (ThisEvent.EventParam == MATCH_TIMER)) {
        nextState = DoneState;
        makeTransition = TRUE;
        ThisEvent.EventType = ES_NO_EVENT;
    } else if ((CurrentState != InitPState) && (CurrentState != DoneState) &&
               (CurrentState != OpponentStrikeState) &&
               (CurrentState != LeaveTapeForOpponentState) &&
               (ThisEvent.EventType == ES_TIMEOUT) &&
               (ThisEvent.EventParam == OPP_RETRY_TIMER)) {
        // Second opponent attempt. A banner volley already in progress finishes first.
        if ((ballsRemaining > 0) && (CurrentState != EngageTowerState)) {
            nextState = StateForSecondOpponent();
            makeTransition = TRUE;
        } else if (ballsRemaining > 0) {
            opponentRetryPending = TRUE;
        }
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
                avoidFromOpponent = FALSE;
                resumePerimeterAfterTower = FALSE;
                opponentFromBeaconEdge    = FALSE;
#ifndef BENCH_TEST_LANE_TOWER
                opponentRetryPending = FALSE;
#endif

#ifdef BENCH_TEST_LANE_TOWER
                // Lane-Keep + Tower test mode skips OpponentStrikeState and runs continuously
                nextState = PerimeterSearchState;
#else
                ES_Timer_InitTimer(MATCH_TIMER, MATCH_DURATION_MS);
                ES_Timer_InitTimer(OPP_RETRY_TIMER, OPP_RETRY_MS);

                // Brief hand-clear delay after power-on before spinning for opponent lock
                nextState = StartupSettleState;
#endif
                makeTransition = TRUE;
                ThisEvent.EventType = ES_NO_EVENT;
            }
            break;

        case StartupSettleState:
            switch (ThisEvent.EventType) {
            case ES_ENTRY:
                Sluggy_StopMotors();
                ES_Timer_InitTimer(NAV_TIMER, STARTUP_SETTLE_MS);
                break;

            case BUMP_PRESSED:
                // Ignore accidental switch-flip finger bumps while settling
                ThisEvent.EventType = ES_NO_EVENT;
                break;

            case ES_TIMEOUT:
                if (ThisEvent.EventParam == NAV_TIMER) {
                    nextState = OpponentStrikeState;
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

        case LeaveTapeForOpponentState:
            switch (ThisEvent.EventType) {
            case ES_ENTRY:
                leaveTapePhase = 0;
                Sluggy_SetLEDs(LED_BANK3, 0x01);
                Sluggy_Drive(LEAVE_TAPE_TURN_SPEED, -LEAVE_TAPE_TURN_SPEED);
                ES_Timer_InitTimer(NAV_TIMER, LEAVE_TAPE_TURN_MS);
                break;

            case BUMP_PRESSED:
                if (HandleBumpInActiveState(ThisEvent.EventParam)) {
                    nextState = AvoidanceState;
                    makeTransition = TRUE;
                }
                ThisEvent.EventType = ES_NO_EVENT;
                break;

            case ES_TIMEOUT:
                if (ThisEvent.EventParam == NAV_TIMER) {
                    if (leaveTapePhase == 0) {
                        leaveTapePhase = 1;
                        Sluggy_Drive(LEAVE_TAPE_DRIVE_SPEED, LEAVE_TAPE_DRIVE_SPEED);
                        ES_Timer_InitTimer(NAV_TIMER, LEAVE_TAPE_DRIVE_MS);
                    } else {
                        opponentRetryPending = FALSE;
                        opponentFromBeaconEdge = FALSE;
                        nextState = OpponentStrikeState;
                        makeTransition = TRUE;
                    }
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

        case OpponentStrikeState:
            if (ThisEvent.EventType == ES_ENTRY) {
#ifndef BENCH_TEST_LANE_TOWER
                opponentRetryPending = FALSE;
#endif
                avoidFromOpponent = FALSE;
                Sluggy_SetLEDs(LED_BANK3, 0x01);
                InitSubOpponentHSM(opponentFromBeaconEdge);
                opponentFromBeaconEdge = FALSE;
            } else {
                ThisEvent = RunSubOpponentHSM(ThisEvent);

                switch (ThisEvent.EventType) {
                case BUMP_PRESSED:
                    avoidFromOpponent = TRUE;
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
                    ES_Timer_StopTimer(NAV_TIMER);
                    ES_Timer_StopTimer(LAUNCHER_TIMER);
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
                InitSubPerimeterHSM(resumePerimeterAfterTower);
                resumePerimeterAfterTower = FALSE;
            } else {
                ThisEvent = RunSubPerimeterHSM(ThisEvent);

                switch (ThisEvent.EventType) {
                case BUMP_PRESSED:
                    if (HandleBumpInActiveState(ThisEvent.EventParam)) {
                        nextState = AvoidanceState;
                        makeTransition = TRUE;
                    }
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

#if !HAS_TRACK_WIRE
                case TOWER_BODY_SEEN:
                case BANNER_FOUND: {
                    // Require active tape following (not Seek/BackOff/Turn) so off-tape
                    // reflections cannot latch open-air dark into a false BANNER_FOUND.
                    uint8_t canEngage =
                        ((ThisEvent.EventType == TOWER_BODY_SEEN) && SubPerimeter_IsWallStable()) ||
                        ((ThisEvent.EventType == BANNER_FOUND) && SubPerimeter_CanEngageBanner());
                    if ((ThisEvent.EventType == TOWER_BODY_SEEN) && !SubPerimeter_CanEngageBanner()) {
                        BannerChecker_ResetTowerLatch();
                    }
#ifdef BENCH_TEST_LANE_TOWER
                    if (canEngage) {
                        nextState = EngageTowerState;
                        makeTransition = TRUE;
                    }
#else
                    if (canEngage && (ballsRemaining > 0)) {
                        nextState = EngageTowerState;
                        makeTransition = TRUE;
                    }
#endif
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;
                }

                case BANNER_LOST:
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;
#else
                case TRACK_WIRE_FOUND:
#ifdef BENCH_TEST_LANE_TOWER
                    nextState = EngageTowerState;
                    makeTransition = TRUE;
#else
                    if (ballsRemaining > 0) {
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
                    resumePerimeterAfterTower = TRUE;
#else
                    if (ballsRemaining == 0) {
                        nextState = DoneState;
                        resumePerimeterAfterTower = FALSE;
                    } else if (opponentRetryPending) {
                        nextState = StateForSecondOpponent();
                    } else {
                        nextState = PerimeterSearchState;
                        resumePerimeterAfterTower = TRUE;
                    }
#endif
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case ES_TIMEOUT:
                    if (ThisEvent.EventParam == NAV_TIMER) {
#ifndef BENCH_TEST_LANE_TOWER
                        if (opponentRetryPending && (ballsRemaining > 0)) {
                            nextState = StateForSecondOpponent();
                        } else {
                            nextState = PerimeterSearchState;
                        }
#else
                        nextState = PerimeterSearchState;
#endif
                        makeTransition = TRUE;
                        ThisEvent.EventType = ES_NO_EVENT;
                    }
                    break;

                case ES_EXIT:
                    ES_Timer_StopTimer(NAV_TIMER);
                    ES_Timer_StopTimer(LAUNCHER_TIMER);
                    ES_Timer_StopTimer(TOWER_COOLDOWN_TIMER);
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
#ifndef BENCH_TEST_LANE_TOWER
                        if (opponentRetryPending && (ballsRemaining > 0)) {
                            nextState = StateForSecondOpponent();
                        } else {
                            nextState = PerimeterSearchState;
                        }
                        avoidFromOpponent = FALSE;
#else
                        avoidFromOpponent = FALSE;
                        nextState = PerimeterSearchState;
#endif
                        makeTransition = TRUE;
                        ThisEvent.EventType = ES_NO_EVENT;
                    }
                    break;

                case TAPE_DETECTED:
                    // Bubbled up from Avoid_ArcBypass when front hits perimeter tape
                    avoidFromOpponent = FALSE;
#ifndef BENCH_TEST_LANE_TOWER
                    if (opponentRetryPending && (ballsRemaining > 0)) {
                        nextState = StateForSecondOpponent();
                    } else {
                        nextState = PerimeterSearchState;
                    }
#else
                    nextState = PerimeterSearchState;
#endif
                    makeTransition = TRUE;
                    ThisEvent.EventType = ES_NO_EVENT;
                    break;

                case ES_EXIT:
                    ES_Timer_StopTimer(NAV_TIMER);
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
