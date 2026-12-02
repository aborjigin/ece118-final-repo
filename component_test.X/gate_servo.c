/*
 * Gate servo test: swings the MG90S between the gate's closed and open positions.
 *
 * Wiring (Nov 24 plan): signal (orange) on Y-07. +5 V and GND come from the PDB 5 V rail,
 * not from the Uno32 pin.
 *
 * MG90S datasheet: a 1.5 ms pulse is center, about 1 ms and 2 ms are the two ends, and it
 * moves 60 degrees in 0.1 s at 4.8 V. RC_Servo.h only accepts MINPULSE..MAXPULSE
 * (1000..2000 us).
 */

#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include "RC_Servo.h"
#include "timers.h"

#define GATE_SERVO RC_PORTY07

// tune these two on the real gate
#define GATE_CLOSED_US 1000
#define GATE_OPEN_US 2000

#define GATE_DWELL_MS 1000

static void WaitMs(unsigned int ms)
{
    unsigned int start = TIMERS_GetTime();

    while (TIMERS_GetTime() - start < ms) {
        ;
    }
}

static void MoveGate(const char *name, unsigned short us)
{
    if (RC_SetPulseTime(GATE_SERVO, us) != SUCCESS) {
        printf("RC_SetPulseTime(%u) failed\r\n", us);
        return;
    }
    printf("%s  (%u us)\r\n", name, us);
}

int main(void)
{
    BOARD_Init();
    TIMERS_Init();
    // setting the pulse before the pin goes live makes the servo start closed, not centered
    if (RC_Init() != SUCCESS || RC_AddPins(GATE_SERVO) != SUCCESS
            || RC_SetPulseTime(GATE_SERVO, GATE_CLOSED_US) != SUCCESS) {
        printf("\r\nRC servo init failed\r\n");
        while (1) {
            ;
        }
    }
    while (RC_ChangePending()) {
        ;
    }

    printf("\r\nGate servo test on Y-07, starting closed\r\n");
    WaitMs(GATE_DWELL_MS);

    while (1) {
        MoveGate("GATE_OPEN", GATE_OPEN_US);
        WaitMs(GATE_DWELL_MS);
        MoveGate("GATE_CLOSED", GATE_CLOSED_US);
        WaitMs(GATE_DWELL_MS);
    }
}
