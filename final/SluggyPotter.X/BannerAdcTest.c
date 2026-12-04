/****************************************************************************
 * File:   BannerAdcTest.c
 * Description:
 *   Live ADC dump for the two top banner sensors, V-4 (left) and V-8 (right).
 *   TCRT5000: a bright surface pulls AO down, so a low count is white and a
 *   high count is dark or open air. Hold each face at the real overhang and
 *   record the numbers this prints.
 ****************************************************************************/

#include <xc.h>
#include <stdio.h>
#include "BOARD.h"
#include "AD.h"
#include "SluggyHardware.h"
#include "BannerAdcTest.h"

#define BANNER_PRINT_MS 250

static void WaitMs(unsigned int ms)
{
    unsigned int start = _CP0_GET_COUNT();
    unsigned int ticks = (BOARD_GetPBClock() / 2000U) * ms;
    while ((_CP0_GET_COUNT() - start) < ticks) {
        ;
    }
}

void BannerAdcTest_Run(void)
{
#if HAS_BANNER_RIGHT
    AD_AddPins(BANNER_LEFT_AD_PIN | BANNER_RIGHT_AD_PIN);
#else
    AD_AddPins(BANNER_LEFT_AD_PIN);
#endif

    printf("\r\nBanner ADC test. V-4 left, V-8 right. Low count = bright, high count = dark.\r\n");
    printf("Record open air, white tower face, and black stripe, each at the real distance.\r\n");
    printf("Current white enter <= %u, white exit >= %u, stripe enter >= %u, stripe exit <= %u.\r\n",
            (unsigned int)TOWER_BRIGHT_ENTER_THRESH,
            (unsigned int)TOWER_BRIGHT_EXIT_THRESH,
            (unsigned int)BANNER_DARK_ENTER_THRESH,
            (unsigned int)BANNER_DARK_EXIT_THRESH);

    for (;;) {
        printf("V4=%4u  V8=%4u\r\n",
                (unsigned int)AD_ReadADPin(BANNER_LEFT_AD_PIN),
#if HAS_BANNER_RIGHT
                (unsigned int)AD_ReadADPin(BANNER_RIGHT_AD_PIN)
#else
                0U
#endif
                );
        WaitMs(BANNER_PRINT_MS);
    }
}
