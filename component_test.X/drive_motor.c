/*
 * Drive motor test: runs each motor alone, then both together, through L298N #1.
 * PUT THE ROBOT ON BLOCKS FIRST. The wheels start turning 2 s after reset.
 *
 * Wiring (Nov 24 plan). Pull the ENA/ENB jumpers on the module and share ground with the Uno32.
 *   Left:  ENA speed PWM Z-06, IN1 Z-03, IN2 Z-05
 *   Right: ENB speed PWM Y-12, IN3 Y-09, IN4 Y-11
 *
 * L298N module: EN low lets the motor coast; EN high with IN1 != IN2 drives it one way or
 * the other. So the PWM goes on EN and the two IN pins are always opposite. The module's
 * 5 V regulator needs at least 7 V on the motor supply input.
 */

#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include "IO_Ports.h"
#include "pwm.h"
#include "timers.h"

#define LEFT_PWM PWM_PORTZ06
#define LEFT_IN1 PORTZ03_LAT
#define LEFT_IN2 PORTZ05_LAT
#define RIGHT_PWM PWM_PORTY12
#define RIGHT_IN3 PORTY09_LAT
#define RIGHT_IN4 PORTY11_LAT

// set to 1 if that wheel turns backward during a "forward" step (or swap its motor leads)
#define LEFT_INVERT 0
#define RIGHT_INVERT 0

// out of MAX_PWM (1000); raise it if the motors hum without turning
#define TEST_DUTY 500

#define START_DELAY_MS 2000
#define STEP_MS 2000
#define REST_MS 1000

typedef struct {
    const char *name;
    int left; // signed duty, + is forward
    int right;
} Step;

static const Step Steps[] = {
    {"LEFT forward", TEST_DUTY, 0},
    {"LEFT reverse", -TEST_DUTY, 0},
    {"RIGHT forward", 0, TEST_DUTY},
    {"RIGHT reverse", 0, -TEST_DUTY},
    {"BOTH forward", TEST_DUTY, TEST_DUTY},
    {"BOTH forward, full speed", MAX_PWM, MAX_PWM},
    {"BOTH reverse", -TEST_DUTY, -TEST_DUTY},
    {"SPIN left", -TEST_DUTY, TEST_DUTY},
    {"SPIN right", TEST_DUTY, -TEST_DUTY},
};

#define NUM_STEPS (sizeof (Steps) / sizeof (Steps[0]))

static void WaitMs(unsigned int ms)
{
    unsigned int start = TIMERS_GetTime();

    while (TIMERS_GetTime() - start < ms) {
        ;
    }
}

static void Drive(int left, int right)
{
    uint8_t leftForward = (left >= 0) ^ LEFT_INVERT;
    uint8_t rightForward = (right >= 0) ^ RIGHT_INVERT;

    LEFT_IN1 = leftForward;
    LEFT_IN2 = !leftForward;
    RIGHT_IN3 = rightForward;
    RIGHT_IN4 = !rightForward;
    if (PWM_SetDutyCycle(LEFT_PWM, abs(left)) != SUCCESS
            || PWM_SetDutyCycle(RIGHT_PWM, abs(right)) != SUCCESS) {
        printf("PWM_SetDutyCycle failed\r\n");
    }
}

int main(void)
{
    unsigned int i;

    BOARD_Init();
    TIMERS_Init();
    if (PWM_Init() != SUCCESS || PWM_AddPins(LEFT_PWM | RIGHT_PWM) != SUCCESS) {
        printf("\r\nPWM init failed\r\n");
        while (1) {
            ;
        }
    }
    Drive(0, 0);
    PORTZ03_TRIS = 0;
    PORTZ05_TRIS = 0;
    PORTY09_TRIS = 0;
    PORTY11_TRIS = 0;

    printf("\r\nDrive motor test, PWM at %u Hz. Wheels off the ground!\r\n", PWM_GetFrequency());
    printf("Starting in %u ms\r\n", START_DELAY_MS);
    WaitMs(START_DELAY_MS);

    while (1) {
        for (i = 0; i < NUM_STEPS; i++) {
            printf("%s  (left %d, right %d of %d)\r\n", Steps[i].name, Steps[i].left,
                    Steps[i].right, MAX_PWM);
            Drive(Steps[i].left, Steps[i].right);
            WaitMs(STEP_MS);
            // coast to a stop before the next step so a reversal never hits a spinning motor
            Drive(0, 0);
            WaitMs(REST_MS);
        }
        printf("--- sequence done, repeating ---\r\n");
    }
}
