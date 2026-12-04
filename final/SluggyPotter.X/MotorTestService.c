/****************************************************************************
 * File:   MotorTestService.c
 * Description:
 *   Bench-test service for Drive L298N #1 (ENB=Y12/Left, ENA=Z06/Right), Dual Flywheel L298N #2
 *   (Y10/X11), and MG90S Gate Servo (Y07, strictly clamped 45 deg: 1500..1950 us).
 *   Uses ONLY LED_BANK1 (Red) & LED_BANK3 (Green) — NEVER Bank 2!
 ****************************************************************************/

#include <stdio.h>
#include "BOARD.h"
#include "serial.h"
#include "RC_Servo.h"
#include "LED.h"
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "SluggyHardware.h"
#include "MotorTestService.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define KEY_POLL_PERIOD_MS      50      /* Check serial input every 50 ms */
#define SERVO_SWEEP_PERIOD_MS   2200    /* Toggle servo every 2.2 s (600 ms open + 1200 ms slow backstroke + dwell) */
#define SERVO_NUDGE_US          50      /* Safe 50 us (~5 deg) calibration step */

typedef struct {
    const char *label;
    int8_t      driveSpeed;     /* -100 to +100 (%) for Left & Right drive */
    uint8_t     shooterPower;   /* 0 to 100 (%) for Flywheels A & B */
    uint16_t    durationMs;     /* Step duration in milliseconds */
} MotorTestStep_t;

static const MotorTestStep_t TestSequence[] = {
    { "FORWARD  SLOW  ",  +40,  40, 2000 },
    { "FORWARD  MED   ",  +70,  70, 2000 },
    { "FORWARD  FAST  ", +100, 100, 2000 },
    { "COAST    PAUSE ",    0,  60,  500 },
    { "REVERSE  SLOW  ",  -40,  40, 2000 },
    { "REVERSE  MED   ",  -70,  70, 2000 },
    { "REVERSE  FAST  ", -100, 100, 2000 },
    { "COAST    PAUSE ",    0,  40,  500 },
};

#define NUM_TEST_STEPS  (sizeof(TestSequence) / sizeof(TestSequence[0]))

/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static uint8_t  MyPriority;
static uint8_t  isRunning     = FALSE;
static uint8_t  stepIndex     = 0;

static uint8_t  servoSweeping = FALSE;
static uint16_t servoPulseUs  = GATE_HOLD_US;

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

static void StopAllSafe(void)
{
    isRunning     = FALSE;
    servoSweeping = FALSE;
    ES_Timer_StopTimer(MOTOR_STEP_TIMER);
    ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
    Sluggy_StopMotors();
    Sluggy_SetLauncherPower(0);
    servoPulseUs = GATE_HOLD_US;
    Sluggy_SetFeederServo(servoPulseUs);
    Sluggy_SetLEDs(LED_BANK1, 0x00);
    Sluggy_SetLEDs(LED_BANK3, 0x00);
}

static uint8_t SpeedToLedBars(int8_t speed)
{
    int8_t mag = (speed < 0) ? -speed : speed;
    if (mag >= 90) return 0x0F;
    if (mag >= 65) return 0x07;
    if (mag >= 35) return 0x03;
    if (mag > 0)   return 0x01;
    return 0x00;
}

static void CommandServo(uint16_t pulseUs, const char *reason)
{
    // Enforce strict 45-degree clamp [GATE_MIN_SAFE_US..GATE_MAX_SAFE_US]
    if (pulseUs < GATE_MIN_SAFE_US) {
        pulseUs = GATE_MIN_SAFE_US;
    } else if (pulseUs > GATE_MAX_SAFE_US) {
        pulseUs = GATE_MAX_SAFE_US;
    }
    servoPulseUs = pulseUs;
    Sluggy_SetFeederServo(servoPulseUs);
    printf("[%lu ms] MG90S GATE (%s): pulse = %u us (Y-07, clamped [%u..%u])\r\n",
            (unsigned long)ES_Timer_GetTime(),
            reason,
            (unsigned int)servoPulseUs,
            (unsigned int)GATE_MIN_SAFE_US,
            (unsigned int)GATE_MAX_SAFE_US);
}

static void ApplyCurrentStep(void)
{
    const MotorTestStep_t *s = &TestSequence[stepIndex];

    Sluggy_Drive(s->driveSpeed, s->driveSpeed);
    Sluggy_SetLauncherPower(s->shooterPower);

    // LED Bank 3 (Green) = Forward, Bank 1 (Red) = Reverse (NEVER touch Bank 2!)
    if (s->driveSpeed > 0) {
        Sluggy_SetLEDs(LED_BANK3, SpeedToLedBars(s->driveSpeed));
        Sluggy_SetLEDs(LED_BANK1, 0x00);
    } else if (s->driveSpeed < 0) {
        Sluggy_SetLEDs(LED_BANK1, SpeedToLedBars(s->driveSpeed));
        Sluggy_SetLEDs(LED_BANK3, 0x00);
    } else {
        Sluggy_SetLEDs(LED_BANK1, 0x00);
        Sluggy_SetLEDs(LED_BANK3, 0x00);
    }

    printf("[%lu ms] STEP %u/%u: %s | Drive L/R = %+4d%% | Flywheels A(Y10)/B(X11) = %3u%% (%u ms)\r\n",
            (unsigned long)ES_Timer_GetTime(),
            (unsigned int)(stepIndex + 1),
            (unsigned int)NUM_TEST_STEPS,
            s->label,
            (int)s->driveSpeed,
            (unsigned int)s->shooterPower,
            (unsigned int)s->durationMs);

    ES_Timer_InitTimer(MOTOR_STEP_TIMER, s->durationMs);
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitMotorTestService(uint8_t Priority)
{
    ES_Event ThisEvent;
    MyPriority = Priority;

    StopAllSafe();
    stepIndex = 0;

    printf("\r\n================================================================\r\n");
    printf("  SLUGGY POTTER MOTOR + FLYWHEEL + 45-DEG SERVO TEST (NOV 24)\r\n");
    printf("================================================================\r\n");
    printf("  Drive L (L298N #1) : ENB=Y12, IN3=Y09, IN4=Y11\r\n");
    printf("  Drive R (L298N #1) : ENA=Z06, IN1=Z03, IN2=Z05\r\n");
    printf("  Flywheels (#2 HW)  : ENA=Y10, ENB=X11 (check JP4!)\r\n");
    printf("  MG90S Gate Servo   : Y07 [CLAMPED 45 deg: %u..%u us]\r\n",
            (unsigned int)GATE_MIN_SAFE_US,
            (unsigned int)GATE_MAX_SAFE_US);
    printf("----------------------------------------------------------------\r\n");
    printf("  Keybinds (115200 baud):\r\n");
    printf("    's' : START / STOP Drive + Flywheel motor cycle\r\n");
    printf("    'r' : Toggle MG90S Gate (%u us <-> %u us = 45 deg)\r\n",
            (unsigned int)GATE_HOLD_US, (unsigned int)GATE_FEED_US);
    printf("    'w' : Toggle continuous MG90S sweep (%u <-> %u us)\r\n",
            (unsigned int)GATE_HOLD_US, (unsigned int)GATE_FEED_US);
    printf("    'a' / 'd' : Nudge MG90S -%u / +%u us inside safe 45-deg span\r\n",
            (unsigned int)SERVO_NUDGE_US, (unsigned int)SERVO_NUDGE_US);
    printf("    'x' or SPACE : Emergency STOP all motors & hold gate (%u us)\r\n",
            (unsigned int)GATE_HOLD_US);
    printf("  Status: STOPPED (waiting for key...)\r\n");
    printf("================================================================\r\n");

    ES_Timer_InitTimer(MOTOR_KEY_TIMER, KEY_POLL_PERIOD_MS);

    ThisEvent.EventType = ES_INIT;
    if (ES_PostToService(MyPriority, ThisEvent) == TRUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

uint8_t PostMotorTestService(ES_Event ThisEvent)
{
    return ES_PostToService(MyPriority, ThisEvent);
}

ES_Event RunMotorTestService(ES_Event ThisEvent)
{
    ES_Event ReturnEvent;
    ReturnEvent.EventType = ES_NO_EVENT;

    switch (ThisEvent.EventType) {
    case ES_INIT:
        ES_Timer_InitTimer(MOTOR_KEY_TIMER, KEY_POLL_PERIOD_MS);
        break;

    case ES_TIMEOUT:
        if (ThisEvent.EventParam == MOTOR_KEY_TIMER) {
            while (!IsReceiveEmpty()) {
                char c = GetChar();
                if ((c == 's') || (c == 'S')) {
                    if (!isRunning) {
                        isRunning = TRUE;
                        stepIndex = 0;
                        printf("\r\n>>> 's': STARTING Drive + Flywheel cycle!\r\n");
                        ApplyCurrentStep();
                    } else {
                        isRunning = FALSE;
                        ES_Timer_StopTimer(MOTOR_STEP_TIMER);
                        Sluggy_StopMotors();
                        Sluggy_SetLauncherPower(0);
                        Sluggy_SetLEDs(LED_BANK1, 0x00);
                        Sluggy_SetLEDs(LED_BANK3, 0x00);
                        printf("\r\n>>> 's': STOPPED Drive & Flywheel motors.\r\n");
                    }
                } else if ((c == 'r') || (c == 'R')) {
                    uint16_t distHold;
                    uint16_t distFeed;
                    uint16_t nextPulse;
                    servoSweeping = FALSE;
                    ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
                    distHold = (servoPulseUs >= GATE_HOLD_US)
                               ? (servoPulseUs - GATE_HOLD_US) : (GATE_HOLD_US - servoPulseUs);
                    distFeed = (servoPulseUs >= GATE_FEED_US)
                               ? (servoPulseUs - GATE_FEED_US) : (GATE_FEED_US - servoPulseUs);
                    nextPulse = (distHold <= distFeed) ? GATE_FEED_US : GATE_HOLD_US;
                    CommandServo(nextPulse, "toggle 'r'");
                } else if ((c == 'w') || (c == 'W')) {
                    if (!servoSweeping) {
                        servoSweeping = TRUE;
                        printf("\r\n>>> 'w': STARTING MG90S sweep (%u <-> %u us every %u ms)...\r\n",
                                (unsigned int)GATE_HOLD_US, (unsigned int)GATE_FEED_US,
                                (unsigned int)SERVO_SWEEP_PERIOD_MS);
                        CommandServo(GATE_FEED_US, "sweep");
                        ES_Timer_InitTimer(SERVO_SWEEP_TIMER, SERVO_SWEEP_PERIOD_MS);
                    } else {
                        servoSweeping = FALSE;
                        ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
                        CommandServo(GATE_HOLD_US, "sweep stop");
                    }
                } else if ((c == 'a') || (c == 'A')) {
                    servoSweeping = FALSE;
                    ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
                    CommandServo((servoPulseUs > (GATE_MIN_SAFE_US + SERVO_NUDGE_US))
                                 ? (servoPulseUs - SERVO_NUDGE_US) : GATE_MIN_SAFE_US,
                                 "nudge 'a'");
                } else if ((c == 'd') || (c == 'D')) {
                    servoSweeping = FALSE;
                    ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
                    CommandServo((servoPulseUs < (GATE_MAX_SAFE_US - SERVO_NUDGE_US))
                                 ? (servoPulseUs + SERVO_NUDGE_US) : GATE_MAX_SAFE_US,
                                 "nudge 'd'");
                } else if ((c == 'x') || (c == 'X') || (c == ' ')) {
                    StopAllSafe();
                    printf("\r\n>>> EMERGENCY STOP: All motors OFF, gate closed (%u us).\r\n",
                            (unsigned int)GATE_HOLD_US);
                }
            }
            {
                uint8_t stepTick;
                for (stepTick = 0U; stepTick < 5U; stepTick++) {
                    Sluggy_ServiceFeederServo();
                }
            }
            ES_Timer_InitTimer(MOTOR_KEY_TIMER, KEY_POLL_PERIOD_MS);
        } else if (ThisEvent.EventParam == MOTOR_STEP_TIMER) {
            if (isRunning) {
                stepIndex = (uint8_t)((stepIndex + 1U) % NUM_TEST_STEPS);
                ApplyCurrentStep();
            }
        } else if (ThisEvent.EventParam == SERVO_SWEEP_TIMER) {
            if (servoSweeping) {
                uint16_t distHold = (servoPulseUs >= GATE_HOLD_US)
                                    ? (servoPulseUs - GATE_HOLD_US) : (GATE_HOLD_US - servoPulseUs);
                uint16_t distFeed = (servoPulseUs >= GATE_FEED_US)
                                    ? (servoPulseUs - GATE_FEED_US) : (GATE_FEED_US - servoPulseUs);
                uint16_t nextPulse = (distHold <= distFeed) ? GATE_FEED_US : GATE_HOLD_US;
                CommandServo(nextPulse, "sweep");
                ES_Timer_InitTimer(SERVO_SWEEP_TIMER, SERVO_SWEEP_PERIOD_MS);
            }
        }
        break;

    default:
        break;
    }

    return ReturnEvent;
}
