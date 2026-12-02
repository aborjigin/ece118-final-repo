/****************************************************************************
 * File:   CumulativeTestService.c
 * Description:
 *   Cumulative bench-test service for ALL Sluggy Potter sensors & bumpers.
 *   - Keeps drive motors, dual flywheels, and gate servo safely at idle.
 *   - Logs every incoming sensor/bumper event immediately with timestamp.
 *   - Prints a 1.0 s dashboard (TEST_DASHBOARD_TIMER) over 115200 baud UART.
 *   - Mirrors live state ONLY on LED Bank 1 (Red = Bumpers) and Bank 3
 *     (Green = Floor Tape) — NEVER touches Bank 2 (shared with X-07..X-10)!
 ****************************************************************************/

#include <stdio.h>
#include "BOARD.h"
#include "AD.h"
#include "LED.h"
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SensorService.h"
#include "CumulativeTestService.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define DASHBOARD_PERIOD_MS     1000    /* Print full summary every 1.0 s */

/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static uint8_t  MyPriority;
static uint32_t totalEvents = 0;

static uint8_t cachedBumpMask  = 0;
static uint8_t cachedTapeMask  = 0;
static uint8_t cachedBeacon    = 0;
static uint8_t cachedBannerSt  = 0;     /* 0 = AIR/IDLE, 1 = TOWER_BRIGHT, 2 = BANNER_DARK */
static uint8_t cachedTrackWire = 0;

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

static uint16_t AdcToMillivolts(uint16_t adcVal)
{
    return (uint16_t)(((uint32_t)adcVal * 3300U) / 1023U);
}

static const char *BannerStateStr(uint8_t state)
{
    if (state == 2) return "BANNER_DARK";
    if (state == 1) return "TOWER_BRIGHT";
    return "AIR/IDLE";
}

static void RefreshLEDs(void)
{
    // Pack populated 4 floor sensors (FL, FR, RL, RR) into 4 green LEDs
    uint8_t tapeLeds = 0;
    if (cachedTapeMask & TAPE_FL_MASK) tapeLeds |= (1 << 0);
    if (cachedTapeMask & TAPE_FR_MASK) tapeLeds |= (1 << 1);
    if (cachedTapeMask & TAPE_RL_MASK) tapeLeds |= (1 << 2);
    if (cachedTapeMask & TAPE_RR_MASK) tapeLeds |= (1 << 3);

    // NEVER touch Bank 2 (X-07..X-10 belong to bumpers!)
    Sluggy_SetLEDs(LED_BANK1, cachedBumpMask & 0x0F);
    Sluggy_SetLEDs(LED_BANK3, tapeLeds);
}

static void PrintDashboard(void)
{
    uint8_t  bumps  = Sluggy_ReadBumpersRaw();
    uint8_t  bcDig  = Sluggy_ReadBeaconDigitalRaw();
    uint16_t bcAdc  = Sluggy_ReadBeaconADC();
    uint16_t bcMv   = AdcToMillivolts(bcAdc);
    uint8_t  estPwm = Sluggy_ComputeOpponentShooterPwm(bcAdc);

    uint16_t bnAdc  = Sluggy_ReadBanner();
    uint16_t bnMv   = AdcToMillivolts(bnAdc);

    uint16_t tFL    = (TAPE_ENABLED_MASK & TAPE_FL_MASK) ? Sluggy_ReadTapeSensor(TAPE_FL_AD_PIN) : 0;
    uint16_t tFC    = (TAPE_ENABLED_MASK & TAPE_FC_MASK) ? Sluggy_ReadTapeSensor(TAPE_FC_AD_PIN) : 0;
    uint16_t tFR    = (TAPE_ENABLED_MASK & TAPE_FR_MASK) ? Sluggy_ReadTapeSensor(TAPE_FR_AD_PIN) : 0;
    uint16_t tRL    = (TAPE_ENABLED_MASK & TAPE_RL_MASK) ? Sluggy_ReadTapeSensor(TAPE_RL_AD_PIN) : 0;
    uint16_t tRC    = (TAPE_ENABLED_MASK & TAPE_RC_MASK) ? Sluggy_ReadTapeSensor(TAPE_RC_AD_PIN) : 0;
    uint16_t tRR    = (TAPE_ENABLED_MASK & TAPE_RR_MASK) ? Sluggy_ReadTapeSensor(TAPE_RR_AD_PIN) : 0;
    uint16_t batAdc = Sluggy_ReadBatteryRaw();

    printf("\r\n========== CUMULATIVE SENSOR & BUMPER MONITOR [%lu ms | Events: %lu] ==========\r\n",
            (unsigned long)ES_Timer_GetTime(),
            (unsigned long)totalEvents);

    printf("4x BUMPERS (X7-10) : FL(X8):%u  FR(X7):%u  RL(X10):%u  RR(X9):%u  (mask=0x%X)\r\n",
            (bumps & BUMP_FL_MASK) ? 1 : 0,
            (bumps & BUMP_FR_MASK) ? 1 : 0,
            (bumps & BUMP_RL_MASK) ? 1 : 0,
            (bumps & BUMP_RR_MASK) ? 1 : 0,
            bumps);

    printf("2kHz BEACON (Z7/V4): DIG(Z7)=%s  ADC(V4)=%4u (%u.%02uV)  EstOppPWM=%u%% (%s)\r\n",
            bcDig ? "FOUND" : "clear",
            bcAdc, bcMv / 1000U, (bcMv % 1000U) / 10U,
            (unsigned int)estPwm,
            (bcAdc < BEACON_SHOOTABLE_ADC) ? "FAR" : "SHOOTABLE");

    printf("FLOOR TAPE FRONT   : FL(V5)=%4u(%u)  FR(V7)=%4u(%u)",
            tFL, (cachedTapeMask & TAPE_FL_MASK) ? 1 : 0,
            tFR, (cachedTapeMask & TAPE_FR_MASK) ? 1 : 0);
    if (TAPE_ENABLED_MASK & TAPE_FC_MASK) {
        printf("  FC(V6)=%4u(%u)", tFC, (cachedTapeMask & TAPE_FC_MASK) ? 1 : 0);
    }
    printf("\r\n");

    printf("FLOOR TAPE REAR    : RL(W3)=%4u(%u)  RR(W5)=%4u(%u)",
            tRL, (cachedTapeMask & TAPE_RL_MASK) ? 1 : 0,
            tRR, (cachedTapeMask & TAPE_RR_MASK) ? 1 : 0);
    if (TAPE_ENABLED_MASK & TAPE_RC_MASK) {
        printf("  RC(W4)=%4u(%u)", tRC, (cachedTapeMask & TAPE_RC_MASK) ? 1 : 0);
    }
    printf("  (mask=0x%02X)\r\n", cachedTapeMask);

    printf("TOP BANNER (V8)    : ADC=%4u (%u.%02uV) | State=%s\r\n",
            bnAdc, bnMv / 1000U, (bnMv % 1000U) / 10U,
            BannerStateStr(cachedBannerSt));

#if HAS_TRACK_WIRE
    {
        uint16_t twAdc = Sluggy_ReadTrackWire();
        uint16_t twMv  = AdcToMillivolts(twAdc);
        printf("TRACK WIRE (V3)    : ADC=%4u (%u.%02uV) | %s\r\n",
                twAdc, twMv / 1000U, (twMv % 1000U) / 10U,
                cachedTrackWire ? "FOUND" : "lost");
    }
#else
    printf("TRACK WIRE (V3)    : DISABLED (HAS_TRACK_WIRE=0; V-8 Optical Mode)\r\n");
#endif

    printf("BATTERY (BAT_VOLT) : ADC=%4u\r\n", batAdc);
    printf("================================================================================\r\n");
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitCumulativeTestService(uint8_t Priority)
{
    ES_Event ThisEvent;
    MyPriority = Priority;

    // Guarantee all actuators remain safely idle
    Sluggy_StopMotors();
    Sluggy_SetLauncherPower(0);
    Sluggy_SetFeederServo(GATE_HOLD_US);

    totalEvents     = 0;
    cachedBumpMask  = Sluggy_ReadBumpersRaw();
    cachedTapeMask  = Sluggy_GetCachedTapeMask();
    cachedBeacon    = Sluggy_ReadBeaconDigitalRaw();
    cachedBannerSt  = 0;
    cachedTrackWire = 0;
    RefreshLEDs();

    printf("\r\n*** SLUGGY POTTER CUMULATIVE SENSOR & BUMPER TEST (NOV 24 MAP) ***\r\n");
    printf("Motors/Flywheels/Gate: LOCKED SAFE | Pull JP7 Bank 2 Jumper!\r\n");
    printf("  Bumpers  : FR=X07, FL=X08, RR=X09, RL=X10 (10k pull-ups to 3.3V)\r\n");
    printf("  Beacon   : Z07 (digital) + V04 (analog envelope)\r\n");
    printf("  Floor    : FL=V05, FR=V07, RL=W03, RR=W05 (enabled=0x%02X)\r\n", TAPE_ENABLED_MASK);
    printf("  Top Ban. : V08 | TrackWire(V03): %s\r\n", HAS_TRACK_WIRE ? "ENABLED" : "OFF");

    ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);

    ThisEvent.EventType = ES_INIT;
    if (ES_PostToService(MyPriority, ThisEvent) == TRUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

uint8_t PostCumulativeTestService(ES_Event ThisEvent)
{
    return ES_PostToService(MyPriority, ThisEvent);
}

ES_Event RunCumulativeTestService(ES_Event ThisEvent)
{
    ES_Event ReturnEvent;
    ReturnEvent.EventType = ES_NO_EVENT;

    switch (ThisEvent.EventType) {
    case ES_INIT:
        ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);
        PrintDashboard();
        break;

    case ES_TIMEOUT:
        if (ThisEvent.EventParam == TEST_DASHBOARD_TIMER) {
            PrintDashboard();
            ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);
        }
        break;

    case BUMP_PRESSED:
    case BUMP_RELEASED:
        totalEvents++;
        cachedBumpMask = (uint8_t)ThisEvent.EventParam;
        RefreshLEDs();
        printf("[%lu ms] EVENT: %-16s | mask=0x%X [FL:%u FR:%u RL:%u RR:%u]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                cachedBumpMask,
                (cachedBumpMask & BUMP_FL_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_FR_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_RL_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_RR_MASK) ? 1 : 0);
        break;

    case BEACON_FOUND:
    case BEACON_LOST:
        totalEvents++;
        cachedBeacon = (ThisEvent.EventType == BEACON_FOUND) ? 1 : 0;
        printf("[%lu ms] EVENT: %-16s | V4 ADC=%u (%u mV) -> EstOppPWM=%u%%\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam),
                (unsigned int)Sluggy_ComputeOpponentShooterPwm(ThisEvent.EventParam));
        break;

    case TAPE_DETECTED:
    case TAPE_CLEARED:
        totalEvents++;
        cachedTapeMask = (uint8_t)ThisEvent.EventParam;
        RefreshLEDs();
        printf("[%lu ms] EVENT: %-16s | mask=0x%02X [FL:%u FR:%u RL:%u RR:%u]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                cachedTapeMask,
                (cachedTapeMask & TAPE_FL_MASK) ? 1 : 0,
                (cachedTapeMask & TAPE_FR_MASK) ? 1 : 0,
                (cachedTapeMask & TAPE_RL_MASK) ? 1 : 0,
                (cachedTapeMask & TAPE_RR_MASK) ? 1 : 0);
        break;

    case TOWER_BODY_SEEN:
        totalEvents++;
        cachedBannerSt = 1;
        printf("[%lu ms] EVENT: %-16s | V8 ADC=%u (%u mV) [Reflective Tower]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam));
        break;

    case TOWER_BODY_LOST:
        totalEvents++;
        cachedBannerSt = 0;
        printf("[%lu ms] EVENT: %-16s | V8 ADC=%u (%u mV)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam));
        break;

    case BANNER_FOUND:
        totalEvents++;
        cachedBannerSt = 2;
        printf("[%lu ms] EVENT: %-16s | V8 ADC=%u (%u mV) [BLACK BANNER!]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam));
        break;

    case BANNER_LOST:
        totalEvents++;
        cachedBannerSt = 1;
        printf("[%lu ms] EVENT: %-16s | V8 ADC=%u (%u mV) [Back on Bright Body]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam));
        break;

    case TRACK_WIRE_FOUND:
    case TRACK_WIRE_LOST:
        totalEvents++;
        cachedTrackWire = (ThisEvent.EventType == TRACK_WIRE_FOUND) ? 1 : 0;
        printf("[%lu ms] EVENT: %-16s | V3 ADC=%u (%u mV)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam));
        break;

    default:
        break;
    }

    return ReturnEvent;
}
