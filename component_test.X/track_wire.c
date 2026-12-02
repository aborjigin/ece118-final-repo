/*
 * Track wire detector test: prints TRACK_WIRE_DETECTED / TRACK_WIRE_LOST with hysteresis,
 * and the raw 10-bit ADC value a few times a second so the thresholds can be tuned.
 *
 * The Nov 24 wiring plan has no track wire pin. V-3 below is a placeholder picked from the
 * plan's spare ADC pins, so set TRACK_WIRE_PIN to wherever the detector really lands.
 *
 * Reading through the ADC works for either kind of detector output: an analog peak-detector
 * level, or a comparator output, which just reads near 0 or near 1023.
 */

#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include "AD.h"
#include "timers.h"

#define TRACK_WIRE_PIN AD_PORTV3

// 1 if the output rises near the wire, 0 if it falls; flip it if the events come out backward
#define TRACK_HIGH_MEANS_DETECTED 1

// starting points only: read the raw values near and away from the wire, then set these
#define TRACK_HIGH_ABOVE 600
#define TRACK_LOW_BELOW 400

#define RAW_PRINT_MS 250

int main(void)
{
    uint8_t high; // raw level with hysteresis applied
    unsigned int raw;
    unsigned int lastPrint;

    BOARD_Init();
    TIMERS_Init();

    // lets TRACK_WIRE_PIN be W-3..W-6 too: those are JTAG pins until this bit is cleared
    DDPCONbits.JTAGEN = 0;

    if (AD_AddPins(TRACK_WIRE_PIN) != SUCCESS) {
        printf("\r\nAD_AddPins failed\r\n");
        while (1) {
            ;
        }
    }
    // the pin only joins the scan at the next ADC interrupt
    while (!(AD_ActivePins() & TRACK_WIRE_PIN)) {
        ;
    }
    // that same interrupt raised the new-data flag for the old scan, so drop it and wait for a full one
    AD_IsNewDataReady();
    while (!AD_IsNewDataReady()) {
        ;
    }

    raw = AD_ReadADPin(TRACK_WIRE_PIN);
    high = raw >= (TRACK_HIGH_ABOVE + TRACK_LOW_BELOW) / 2;
    printf("\r\nTrack wire test (high >= %u, low <= %u)\r\n", TRACK_HIGH_ABOVE, TRACK_LOW_BELOW);
    printf("  starts %s  raw=%u\r\n",
            (high == TRACK_HIGH_MEANS_DETECTED) ? "DETECTED" : "NOT detected", raw);
    lastPrint = TIMERS_GetTime();

    while (1) {
        if (AD_IsNewDataReady()) {
            uint8_t was = high;

            raw = AD_ReadADPin(TRACK_WIRE_PIN);
            if (raw >= TRACK_HIGH_ABOVE) {
                high = TRUE;
            } else if (raw <= TRACK_LOW_BELOW) {
                high = FALSE;
            }
            if (high != was) {
                printf("[%u ms] %s  raw=%u\r\n", TIMERS_GetTime(),
                        (high == TRACK_HIGH_MEANS_DETECTED) ? "TRACK_WIRE_DETECTED" : "TRACK_WIRE_LOST",
                        raw);
            }
        }

        if (TIMERS_GetTime() - lastPrint >= RAW_PRINT_MS) {
            lastPrint = TIMERS_GetTime();
            printf("raw=%u  %s\r\n", AD_ReadADPin(TRACK_WIRE_PIN),
                    (high == TRACK_HIGH_MEANS_DETECTED) ? "detected" : "not detected");
        }
    }
}
