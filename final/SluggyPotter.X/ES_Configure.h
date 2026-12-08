/****************************************************************************
 * Module
 *     ES_Configure.h
 *
 * Description
 *     Events and Services Framework configuration for Sluggy Potter and the
 *     Philosopher's Slime (ECE-118 Final Project).
 *     Defines all system events, event checkers, timers, and services.
 *
 *   OPERATING MODES (define exactly one):
 *     1. #define COMPETITION_MODE   -> Full autonomous Sluggy Potter robot HSM.
 *     2. Comment COMPETITION_MODE out -> Cumulative test of ALL sensors & bumpers
 *                                      (4x Bumpers, Digital Beacon Z-07, 4x Floor Tape,
 *                                       Dual Top Banner V-4/V-8, Optional V-3, Battery)
 *                                      plus a serial menu for each Drive wheel, Flywheel,
 *                                      MG90S Gate Servo (Y-07, + 'v' Calibration Sub-Menu),
 *                                      and Fan (Z-11).
 *     3. #define BENCH_TEST_MOTORS  -> Simple actuator test ('s' cycles Drive +
 *                                      Dual Flywheels, 'r'/'w'/'a'/'d' tests 45-deg
 *                                      MG90S gate servo on Y-07). Comment COMPETITION_MODE out.
 *     4. #define BENCH_TEST_LANE_TOWER -> Autonomous Lane-Keep + Tower test ONLY
 *                                      (skips OpponentStrikeState; bumps logged on
 *                                       LED_BANK1 & serial, ignored while backing up).
 *                                      Comment COMPETITION_MODE out.
 *     5. #define BENCH_TEST_BANNER_ADC -> Print V-4 and V-8 ADC counts only.
 *                                      Comment COMPETITION_MODE out. No motors.
 ****************************************************************************/

#ifndef CONFIGURE_H
#define CONFIGURE_H

/****************************************************************************/
// Select Operating Mode (define exactly one; comment the others out)
#define COMPETITION_MODE
//#define BENCH_TEST_MOTORS
//#define BENCH_TEST_LANE_TOWER
//#define BENCH_TEST_BANNER_ADC

// Keyboard input test harness (uncomment to inject events over serial)
//#define USE_KEYBOARD_INPUT
//#define POSTFUNCTION_FOR_KEYBOARD_INPUT PostSluggyHSM

// TattleTale state and event printing. Off: the dump stops Timer1 and blocks
// on the UART, which stalls the robot.
#if !defined(BENCH_TEST_MOTORS) && (defined(COMPETITION_MODE) || defined(BENCH_TEST_LANE_TOWER))
//#define USE_TATTLETALE
#endif

// Uncomment to hide ES_ENTRY and ES_EXIT lines from TattleTale output
//#define SUPPRESS_EXIT_ENTRY_IN_TATTLE

/****************************************************************************/
// Automatic event-consumer routing (routes SensorService & EventCheckers)
/****************************************************************************/
#if !defined(COMPETITION_MODE) && !defined(BENCH_TEST_MOTORS) && !defined(BENCH_TEST_LANE_TOWER)
#define TARGET_EVENT_HEADER "CumulativeTestService.h"
#define TARGET_EVENT_POSTER PostCumulativeTestService
#else
#define TARGET_EVENT_HEADER "SluggyHSM.h"
#define TARGET_EVENT_POSTER PostSluggyHSM
#endif

/****************************************************************************/
// System and User-Defined Events
// Enum_To_String.py automatically keeps EventNames[] synchronized below.
/****************************************************************************/
typedef enum {
    ES_NO_EVENT,
    ES_ERROR,               /* used to indicate an error from the service */
    ES_INIT,                /* used to transition from initial pseudo-state */
    ES_ENTRY,               /* used to enter a state */
    ES_EXIT,                /* used to exit a state */
    ES_KEYINPUT,            /* used to signify a key has been pressed */
    ES_LISTEVENTS,          /* used to list events in keyboard input */
    ES_TIMEOUT,             /* signals that a timer has expired (param = Timer#) */
    ES_TIMERACTIVE,         /* signals that a timer has become active */
    ES_TIMERSTOPPED,        /* signals that a timer has stopped */
    /* User-defined Sluggy Potter events start here */
    BUMP_PRESSED,           /* EventParam = 4-bit bumper bitmask (FL|FR|RL|RR) */
    BUMP_RELEASED,          /* EventParam = 4-bit bumper bitmask */
    TAPE_DETECTED,          /* EventParam = 6-bit floor tape bitmask */
    TAPE_CLEARED,           /* EventParam = 6-bit floor tape bitmask */
    BEACON_FOUND,           /* 2 kHz opponent IR beacon detected (param = 1 digital) */
    BEACON_LOST,            /* 2 kHz opponent IR beacon lost (param = 0 digital) */
    TOWER_BODY_SEEN,        /* Top V-4/V-8 entered reflective tower surface */
    TOWER_BODY_LOST,        /* Top V-4/V-8 left reflective tower surface */
    BANNER_FOUND,           /* Top banner dark notch detected (param = bit0:V4, bit1:V8) */
    BANNER_LOST,            /* Both top banner sensors exited dark notch (param = 0) */
    TRACK_WIRE_FOUND,       /* Optional 24-26 kHz track wire detected on V-3 */
    TRACK_WIRE_LOST,        /* Optional 24-26 kHz track wire lost on V-3 */
    SHOT_FIRED,             /* One ping-pong ball gated (param: 0=opp, 1=tower) */
    VOLLEY_COMPLETE,        /* Multi-ball burst finished (param: 0=opp, 1=tower) */
    BATTERY_CONNECTED,
    BATTERY_DISCONNECTED,
    /* User-defined events end here */
    NUMBEROFEVENTS,
} ES_EventTyp_t;

static const char *EventNames[] = {
	"ES_NO_EVENT",
	"ES_ERROR",
	"ES_INIT",
	"ES_ENTRY",
	"ES_EXIT",
	"ES_KEYINPUT",
	"ES_LISTEVENTS",
	"ES_TIMEOUT",
	"ES_TIMERACTIVE",
	"ES_TIMERSTOPPED",
	"BUMP_PRESSED",
	"BUMP_RELEASED",
	"TAPE_DETECTED",
	"TAPE_CLEARED",
	"BEACON_FOUND",
	"BEACON_LOST",
	"TOWER_BODY_SEEN",
	"TOWER_BODY_LOST",
	"BANNER_FOUND",
	"BANNER_LOST",
	"TRACK_WIRE_FOUND",
	"TRACK_WIRE_LOST",
	"SHOT_FIRED",
	"VOLLEY_COMPLETE",
	"BATTERY_CONNECTED",
	"BATTERY_DISCONNECTED",
	"NUMBEROFEVENTS",
};


/****************************************************************************/
// Event checking header file and function list
#define EVENT_CHECK_HEADER "SluggyEventCheckers.h"

#ifdef BENCH_TEST_MOTORS
#define EVENT_CHECK_LIST CheckNoOp
#else
#define EVENT_CHECK_LIST \
    CheckTapeSensors, \
    CheckBannerAndTower, \
    CheckTrackWire
#endif

/****************************************************************************/
// Timer response routing (all 16 timers must be defined)
#define TIMER_UNUSED ((pPostFunc)0)
#ifdef BENCH_TEST_MOTORS
#define TIMER0_RESP_FUNC  TIMER_UNUSED
#define TIMER1_RESP_FUNC  TIMER_UNUSED
#define TIMER2_RESP_FUNC  TIMER_UNUSED
#define TIMER3_RESP_FUNC  TIMER_UNUSED
#define TIMER4_RESP_FUNC  TIMER_UNUSED
#define TIMER5_RESP_FUNC  TIMER_UNUSED
#define TIMER6_RESP_FUNC  TIMER_UNUSED
#define TIMER7_RESP_FUNC  TIMER_UNUSED
#define TIMER8_RESP_FUNC  PostMotorTestService
#define TIMER9_RESP_FUNC  PostMotorTestService
#define TIMER10_RESP_FUNC PostMotorTestService
#elif !defined(COMPETITION_MODE) && !defined(BENCH_TEST_LANE_TOWER)
#define TIMER0_RESP_FUNC  PostSensorService
#define TIMER1_RESP_FUNC  TIMER_UNUSED
#define TIMER2_RESP_FUNC  TIMER_UNUSED
#define TIMER3_RESP_FUNC  TIMER_UNUSED
#define TIMER4_RESP_FUNC  TIMER_UNUSED
#define TIMER5_RESP_FUNC  TIMER_UNUSED
#define TIMER6_RESP_FUNC  TIMER_UNUSED
#define TIMER7_RESP_FUNC  PostCumulativeTestService
#define TIMER8_RESP_FUNC  PostCumulativeTestService
#define TIMER9_RESP_FUNC  TIMER_UNUSED
#define TIMER10_RESP_FUNC PostCumulativeTestService
#else
#define TIMER0_RESP_FUNC  PostSensorService
#define TIMER1_RESP_FUNC  PostSluggyHSM
#define TIMER2_RESP_FUNC  PostSluggyHSM
#define TIMER3_RESP_FUNC  PostSluggyHSM
#define TIMER4_RESP_FUNC  PostSluggyHSM
#define TIMER5_RESP_FUNC  TIMER_UNUSED
#define TIMER6_RESP_FUNC  PostSluggyHSM
#define TIMER7_RESP_FUNC  PostSluggyHSM
#define TIMER8_RESP_FUNC  TIMER_UNUSED
#define TIMER9_RESP_FUNC  TIMER_UNUSED
#define TIMER10_RESP_FUNC TIMER_UNUSED
#endif
#if defined(BENCH_TEST_MOTORS) || (!defined(COMPETITION_MODE) && !defined(BENCH_TEST_LANE_TOWER))
#define TIMER11_RESP_FUNC TIMER_UNUSED
#define TIMER12_RESP_FUNC TIMER_UNUSED
#else
#define TIMER11_RESP_FUNC PostSluggyHSM
#define TIMER12_RESP_FUNC PostSluggyHSM
#endif
#define TIMER13_RESP_FUNC TIMER_UNUSED
#define TIMER14_RESP_FUNC TIMER_UNUSED
#define TIMER15_RESP_FUNC TIMER_UNUSED

/****************************************************************************/
// Symbolic timer names (must match TIMERx_RESP_FUNC above)
#define SENSOR_POLL_TIMER     0  /* Periodic 10 ms Bumper (X7-10) & Beacon (Z7) poll */
#define NAV_TIMER             1  /* Drive/turn/backup/scan maneuver timer */
#define LAUNCHER_TIMER        2  /* Flywheel spin-up & 45-deg gate timing */
#define COLLISION_TIMER       3  /* Watchdog to ensure contact broken < 5 s */
#define MATCH_TIMER           4  /* 2-minute (120,000 ms) competition round timer */
#define BEACON_SAMPLE_TIMER   6  /* Spare/unused (Z-07 digital-only beacon mode) */
#define TOWER_COOLDOWN_TIMER  7  /* Leave-zone timer to avoid re-shooting same tower */
#define TEST_DASHBOARD_TIMER  7  /* Periodic 1000 ms dashboard when COMPETITION_MODE is off */
#define MOTOR_KEY_TIMER       8  /* Periodic 50 ms serial key poll for MotorTestService */
#define MOTOR_STEP_TIMER      9  /* Step duration timer for MotorTestService */
#define SERVO_SWEEP_TIMER    10  /* Auto-sweep timer for MG90S servo test */
#define PERIM_STEER_TIMER    11  /* SubPerimeterHSM short dwell / gap / analog trim timer */
#define PERIM_STATE_TIMER    12  /* SubPerimeterHSM maneuver & phase duration timer */

/****************************************************************************/
// Maximum and active number of services (up to 8 supported)
#define MAX_NUM_SERVICES 8

#ifdef BENCH_TEST_MOTORS
#define NUM_SERVICES 2
#else
#define NUM_SERVICES 3
#endif

/****************************************************************************/
// Service 0 (Lowest Priority): Keyboard Input Harness
#define SERV_0_HEADER "ES_KeyboardInput.h"
#define SERV_0_INIT   InitKeyboardInput
#define SERV_0_RUN    RunKeyboardInput
#define SERV_0_QUEUE_SIZE 9

#ifdef BENCH_TEST_MOTORS
/****************************************************************************/
// Service 1 (Motor Test Mode): Motor + Dual Flywheel + 45-deg Servo Tester
#if NUM_SERVICES > 1
#define SERV_1_HEADER "MotorTestService.h"
#define SERV_1_INIT   InitMotorTestService
#define SERV_1_RUN    RunMotorTestService
#define SERV_1_QUEUE_SIZE 8
#endif
#else
/****************************************************************************/
// Service 1: Periodic Bumper (X-07..X-10) & Digital Beacon (Z-07) Debouncer
#if NUM_SERVICES > 1
#define SERV_1_HEADER "SensorService.h"
#define SERV_1_INIT   InitSensorService
#define SERV_1_RUN    RunSensorService
#define SERV_1_QUEUE_SIZE 8
#endif

/****************************************************************************/
// Service 2 (Highest Priority): CumulativeTestService OR Top-Level SluggyHSM
#if NUM_SERVICES > 2
#if !defined(COMPETITION_MODE) && !defined(BENCH_TEST_LANE_TOWER)
#define SERV_2_HEADER "CumulativeTestService.h"
#define SERV_2_INIT   InitCumulativeTestService
#define SERV_2_RUN    RunCumulativeTestService
#define SERV_2_QUEUE_SIZE 16
#else
#define SERV_2_HEADER "SluggyHSM.h"
#define SERV_2_INIT   InitSluggyHSM
#define SERV_2_RUN    RunSluggyHSM
#define SERV_2_QUEUE_SIZE 16
#endif
#endif
#endif /* BENCH_TEST_MOTORS */

#if NUM_SERVICES > 3
#define SERV_3_HEADER "TestService.h"
#define SERV_3_INIT   TestServiceInit
#define SERV_3_RUN    TestServiceRun
#define SERV_3_QUEUE_SIZE 3
#endif

#if NUM_SERVICES > 4
#define SERV_4_HEADER "TestService.h"
#define SERV_4_INIT   TestServiceInit
#define SERV_4_RUN    TestServiceRun
#define SERV_4_QUEUE_SIZE 3
#endif

#if NUM_SERVICES > 5
#define SERV_5_HEADER "TestService.h"
#define SERV_5_INIT   TestServiceInit
#define SERV_5_RUN    TestServiceRun
#define SERV_5_QUEUE_SIZE 3
#endif

#if NUM_SERVICES > 6
#define SERV_6_HEADER "TestService.h"
#define SERV_6_INIT   TestServiceInit
#define SERV_6_RUN    TestServiceRun
#define SERV_6_QUEUE_SIZE 3
#endif

#if NUM_SERVICES > 7
#define SERV_7_HEADER "TestService.h"
#define SERV_7_INIT   TestServiceInit
#define SERV_7_RUN    TestServiceRun
#define SERV_7_QUEUE_SIZE 3
#endif

/****************************************************************************/
// Keyboard input posting function
#define POST_KEY_FUNC ES_PostAll

/****************************************************************************/
// Distribution lists (not currently used)
#define NUM_DIST_LISTS 0
#if NUM_DIST_LISTS > 0
#define DIST_LIST0 PostSluggyHSM
#endif

#endif /* CONFIGURE_H */
