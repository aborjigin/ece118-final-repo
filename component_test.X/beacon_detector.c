/*
 * Beacon detector test: prints BEACON_DETECTED / BEACON_LOST as the detector output changes.
 *
 * Wiring (Nov 24 plan): detector OUT -> Z-07, detector powered from 3.3 V.
 *
 * Z-07 is a digital-only pin, so there is no raw ADC value to print; the analog hysteresis
 * lives in the detector's own comparator. The debounce here covers what that leaves, such
 * as the output flickering when the beacon is right at the edge of range.
 */

#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include "IO_Ports.h"
#include "timers.h"

#define BEACON_TRIS PORTZ07_TRIS
#define BEACON_BIT PORTZ07_BIT

// pin level while the detector sees the 2 kHz beacon; flip it if the events come out backward
#define BEACON_DETECTED_LEVEL 1

// the output has to hold its new level this long before the change counts
#define BEACON_DEBOUNCE_MS 10

int main(void)
{
    uint8_t detected; // debounced state
    unsigned int disagreeSince;

    BOARD_Init();
    TIMERS_Init();
    BEACON_TRIS = 1;

    detected = (BEACON_BIT == BEACON_DETECTED_LEVEL);
    disagreeSince = TIMERS_GetTime();
    printf("\r\nBeacon detector test, debounce %u ms\r\n", BEACON_DEBOUNCE_MS);
    printf("  Z-07 reads %u, so the beacon starts %s\r\n", (unsigned int) BEACON_BIT,
            detected ? "DETECTED" : "NOT detected");

    while (1) {
        uint8_t raw = (BEACON_BIT == BEACON_DETECTED_LEVEL);
        unsigned int now = TIMERS_GetTime();

        if (raw == detected) {
            // pin agrees with the debounced state, so any flicker restarts the wait
            disagreeSince = now;
        } else if (now - disagreeSince >= BEACON_DEBOUNCE_MS) {
            detected = raw;
            disagreeSince = now;
            printf("[%u ms] %s\r\n", now, detected ? "BEACON_DETECTED" : "BEACON_LOST");
        }
    }
}
