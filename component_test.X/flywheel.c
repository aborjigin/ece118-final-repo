/*
 * Flywheel test: runs each flywheel alone, then both together at rising PWM duties,
 * through L298N #2.
 * KEEP FINGERS AND LOOSE WIRES CLEAR. The wheels spin up 2 s after reset.
 *
 * Wiring (Nov 24 plan). IN1-IN4 are hard-wired on the module for one spin direction, so
 * only the two enables are driven. Pull the ENA/ENB jumpers and share ground with the Uno32.
 *   Flywheel A: ENA PWM Y-10
 *   Flywheel B: ENB PWM X-11
 */

#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include "pwm.h"
#include "timers.h"

#define FLYWHEEL_A PWM_PORTY10
#define FLYWHEEL_B PWM_PORTX11

#define START_DELAY_MS 2000
#define STEP_MS 3000
// flywheels coast for a while, so give them time to slow before the next step
#define REST_MS 2000

typedef struct {
    const char *name;
    unsigned int dutyA; // out of MAX_PWM (1000)
    unsigned int dutyB;
} Step;

static const Step Steps[] = {
    {"A only", 500, 0},
    {"B only", 0, 500},
    {"BOTH", 300, 300},
    {"BOTH", 500, 500},
    {"BOTH", 700, 700},
    {"BOTH, full speed", MAX_PWM, MAX_PWM},
};

#define NUM_STEPS (sizeof (Steps) / sizeof (Steps[0]))

static void WaitMs(unsigned int ms)
{
    unsigned int start = TIMERS_GetTime();

    while (TIMERS_GetTime() - start < ms) {
        ;
    }
}

static void Spin(unsigned int dutyA, unsigned int dutyB)
{
    if (PWM_SetDutyCycle(FLYWHEEL_A, dutyA) != SUCCESS
            || PWM_SetDutyCycle(FLYWHEEL_B, dutyB) != SUCCESS) {
        printf("PWM_SetDutyCycle failed\r\n");
    }
}

int main(void)
{
    unsigned int i;

    BOARD_Init();
    TIMERS_Init();
    if (PWM_Init() != SUCCESS || PWM_AddPins(FLYWHEEL_A | FLYWHEEL_B) != SUCCESS) {
        printf("\r\nPWM init failed\r\n");
        while (1) {
            ;
        }
    }

    printf("\r\nFlywheel test, PWM at %u Hz. Keep clear of the wheels!\r\n", PWM_GetFrequency());
    printf("Starting in %u ms\r\n", START_DELAY_MS);
    WaitMs(START_DELAY_MS);

    while (1) {
        for (i = 0; i < NUM_STEPS; i++) {
            printf("%s  (A %u, B %u of %d)\r\n", Steps[i].name, Steps[i].dutyA, Steps[i].dutyB,
                    MAX_PWM);
            Spin(Steps[i].dutyA, Steps[i].dutyB);
            WaitMs(STEP_MS);
            Spin(0, 0);
            WaitMs(REST_MS);
        }
        printf("--- sequence done, repeating ---\r\n");
    }
}
