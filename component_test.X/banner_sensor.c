/*
 * Banner ADC check for the two top TCRT5000 sensors.
 * Prints the raw 10-bit count of V-4 (left) and V-8 (right) four times a second.
 * Hold the sensor at the real tower distance and record the lines in front of
 * the white tower face, in front of the black stripe, and with nothing in front.
 *
 * AO is the phototransistor under a 10k pull-up. A close light surface pulls the
 * count down. A dark surface, or anything out of range, leaves the count high.
 * TCRT5000 datasheet: response peaks at 2.5 mm and is usable from about 0.2 to 15 mm.
 *
 * VCC = 3.3 V. V-4 and V-8 are analog inputs, not JTAG pins.
 */

#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include "AD.h"
#include "timers.h"

#define BANNER_LEFT_PIN   AD_PORTV4
#define BANNER_RIGHT_PIN  AD_PORTV8
#define RAW_PRINT_MS      250

int main(void)
{
    unsigned int pins = BANNER_LEFT_PIN | BANNER_RIGHT_PIN;
    unsigned int lastPrint;

    BOARD_Init();
    TIMERS_Init();

    if (AD_AddPins(pins) != SUCCESS) {
        printf("\r\nAD_AddPins failed\r\n");
        while (1) {
            ;
        }
    }
    while ((AD_ActivePins() & pins) != pins) {
        ;
    }
    AD_IsNewDataReady();
    while (!AD_IsNewDataReady()) {
        ;
    }

    printf("\r\nBanner ADC. V4 = left, V8 = right. Raw 0-1023, low = bright.\r\n");
    printf("Hold at the tower distance. Record white face, black stripe, and open air.\r\n");
    lastPrint = TIMERS_GetTime();

    while (1) {
        if ((TIMERS_GetTime() - lastPrint) >= RAW_PRINT_MS) {
            lastPrint = TIMERS_GetTime();
            printf("[%u ms] V4=%u  V8=%u\r\n",
                    lastPrint,
                    AD_ReadADPin(BANNER_LEFT_PIN),
                    AD_ReadADPin(BANNER_RIGHT_PIN));
        }
    }
}
