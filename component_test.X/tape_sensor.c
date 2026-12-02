/*
 * Tape sensor test: the 6 floor sensors plus the top banner sensor, TCRT5000 modules on AO.
 * Prints ON_LIGHT / OFF_LIGHT when a sensor crosses its thresholds, and the raw 10-bit ADC
 * value of every sensor a few times a second so the thresholds can be tuned.
 *
 * Wiring (Nov 24 plan), module VCC = 3.3 V:
 *   FL Front Left V-5, FC Front Center V-6, FR Front Right V-7, BAN Top banner V-8
 *   RL Rear Left W-3,  RC Rear Center W-4,  RR Rear Right W-5
 *
 * On the module, AO is the phototransistor collector under a 10k pull-up. A light surface
 * reflects the IR, the transistor conducts and AO falls; black tape, or nothing in range,
 * leaves AO near VCC. So a low raw value means light and a high one means dark.
 * TCRT5000 datasheet: strongest at 2.5 mm and usable from 0.2 to 15 mm, so the banner
 * sensor only sees a banner that is within about 15 mm of it.
 */

#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include "AD.h"
#include "timers.h"

// starting points only: read the raw values over the field and over tape, then set these
#define LIGHT_BELOW 400
#define DARK_ABOVE 600

#define RAW_PRINT_MS 250

typedef struct {
    const char *name;
    unsigned int adPin;
    unsigned int lightBelow; // raw at or below this = on light
    unsigned int darkAbove; // raw at or above this = off light; in between keeps the old state
    uint8_t onLight;
} TapeSensor;

// each sensor has its own pair so one that sits higher or lower can be tuned alone
static TapeSensor Sensors[] = {
    {"FL", AD_PORTV5, LIGHT_BELOW, DARK_ABOVE},
    {"FC", AD_PORTV6, LIGHT_BELOW, DARK_ABOVE},
    {"FR", AD_PORTV7, LIGHT_BELOW, DARK_ABOVE},
    {"BAN", AD_PORTV8, LIGHT_BELOW, DARK_ABOVE},
    {"RL", AD_PORTW3, LIGHT_BELOW, DARK_ABOVE},
    {"RC", AD_PORTW4, LIGHT_BELOW, DARK_ABOVE},
    {"RR", AD_PORTW5, LIGHT_BELOW, DARK_ABOVE},
};

#define NUM_SENSORS (sizeof (Sensors) / sizeof (Sensors[0]))

int main(void)
{
    unsigned int pins = 0;
    unsigned int lastPrint;
    unsigned int i;

    BOARD_Init();
    TIMERS_Init();

    /* W-3, W-4 and W-5 are the PIC32's JTAG pins (TDO, TMS, TDI). JTAG owns them after every
       reset until this bit is cleared, and the course library never clears it. */
    DDPCONbits.JTAGEN = 0;

    for (i = 0; i < NUM_SENSORS; i++) {
        pins |= Sensors[i].adPin;
    }
    if (AD_AddPins(pins) != SUCCESS) {
        printf("\r\nAD_AddPins failed\r\n");
        while (1) {
            ;
        }
    }
    // the pins only join the scan at the next ADC interrupt
    while ((AD_ActivePins() & pins) != pins) {
        ;
    }
    // that same interrupt raised the new-data flag for the old scan, so drop it and wait for a full one
    AD_IsNewDataReady();
    while (!AD_IsNewDataReady()) {
        ;
    }

    printf("\r\nTape sensor test. In the raw lines L = on light, D = off light.\r\n");
    for (i = 0; i < NUM_SENSORS; i++) {
        TapeSensor *s = &Sensors[i];
        unsigned int raw = AD_ReadADPin(s->adPin);

        s->onLight = raw < (s->lightBelow + s->darkAbove) / 2;
        printf("  %s starts %s  raw=%u  (light <= %u, dark >= %u)\r\n", s->name,
                s->onLight ? "ON_LIGHT" : "OFF_LIGHT", raw, s->lightBelow, s->darkAbove);
    }
    lastPrint = TIMERS_GetTime();

    while (1) {
        if (AD_IsNewDataReady()) {
            for (i = 0; i < NUM_SENSORS; i++) {
                TapeSensor *s = &Sensors[i];
                unsigned int raw = AD_ReadADPin(s->adPin);

                if (s->onLight && raw >= s->darkAbove) {
                    s->onLight = FALSE;
                    printf("[%u ms] %s OFF_LIGHT  raw=%u\r\n", TIMERS_GetTime(), s->name, raw);
                } else if (!s->onLight && raw <= s->lightBelow) {
                    s->onLight = TRUE;
                    printf("[%u ms] %s ON_LIGHT  raw=%u\r\n", TIMERS_GetTime(), s->name, raw);
                }
            }
        }

        if (TIMERS_GetTime() - lastPrint >= RAW_PRINT_MS) {
            lastPrint = TIMERS_GetTime();
            printf("raw");
            for (i = 0; i < NUM_SENSORS; i++) {
                printf("  %s=%u/%c", Sensors[i].name, AD_ReadADPin(Sensors[i].adPin),
                        Sensors[i].onLight ? 'L' : 'D');
            }
            printf("\r\n");
        }
    }
}
