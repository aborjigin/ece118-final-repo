/****************************************************************************
 * File:   SluggyMain.c
 * Description:
 *   Entry point for Sluggy Potter and the Philosopher's Slime (ECE-118).
 *   Initializes Uno32 board & robot hardware, then launches the ES_Framework.
 ****************************************************************************/

#include <xc.h>
#include <stdio.h>
#include "BOARD.h"
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "SluggyHardware.h"
#ifdef BENCH_TEST_BANNER_ADC
#include "BannerAdcTest.c"
#endif

void main(void)
{
    ES_Return_t ErrorType;

    BOARD_Init();

    printf("\r\n========================================\r\n");
    printf("  Sluggy Potter & the Philosopher's Slime\r\n");
    printf("  ECE-118 ES_Framework Starter\r\n");
    printf("========================================\r\n");

#ifdef BENCH_TEST_BANNER_ADC
    BannerAdcTest_Run();
#endif

    // Initialize robot sensors, motors, servos, and diagnostic LEDs
    Sluggy_Init();

    // Initialize and run the Events & Services Framework (never returns normally)
    ErrorType = ES_Initialize();
    if (ErrorType == Success) {
        ErrorType = ES_Run();
    }

    // Should never reach here unless a fatal framework error occurs
    Sluggy_StopMotors();
    Sluggy_SetLauncherPower(0);

    switch (ErrorType) {
    case FailedPointer:
        printf("ES_Framework Error: Failed on NULL pointer\r\n");
        break;
    case FailedInit:
        printf("ES_Framework Error: Failed Initialization\r\n");
        break;
    default:
        printf("ES_Framework Error: Other Failure (%d)\r\n", ErrorType);
        break;
    }

    for (;;) {
        ;
    }
}
