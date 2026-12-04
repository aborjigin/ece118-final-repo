/****************************************************************************
 * File:   SensorService.c
 * Description:
 *   Periodic debouncing service (10 ms tick on SENSOR_POLL_TIMER) for:
 *     - 4x Mechanical Bumper Switches on PORT_X (X-07..X-10), 30 ms debounce.
 *     - 2 kHz Opponent Beacon digital output on Z-07, 20 ms debounce
 *       (digital detect/not-detected in EventParam).
 ****************************************************************************/

#include "BOARD.h"
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "LED.h"
#include "SluggyHardware.h"
#include "SensorService.h"
#include TARGET_EVENT_HEADER

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define SENSOR_POLL_PERIOD_MS       10  /* 100 Hz polling rate */
#define BUMP_DEBOUNCE_SAMPLES       3   /* 30 ms stable window for bumpers */
#define BEACON_DEBOUNCE_SAMPLES     4   /* 40 ms stable window for Z-07 beacon */

/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static uint8_t MyPriority;

static uint8_t debouncedBumpers = 0x00;
static uint8_t lastRawBumpers   = 0x00;
static uint8_t bumpStableCount  = 0;

static uint8_t debouncedBeacon  = 0;
static uint8_t lastRawBeacon    = 0;
static uint8_t beaconStableCount = 0;

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t SensorService_GetBumpers(void)
{
    return debouncedBumpers;
}

uint8_t SensorService_GetBeacon(void)
{
    return debouncedBeacon;
}

uint8_t InitSensorService(uint8_t Priority)
{
    ES_Event ThisEvent;
    MyPriority = Priority;

    // Seed initial debounced states without firing spurious startup edges
    debouncedBumpers = Sluggy_ReadBumpersRaw();
    lastRawBumpers   = debouncedBumpers;
    bumpStableCount  = 0;

    debouncedBeacon   = Sluggy_ReadBeaconDigitalRaw();
    lastRawBeacon     = debouncedBeacon;
    beaconStableCount = 0;

    // Mirror initial bumper state on LED Bank 1 (Red) — never touch Bank 2
    Sluggy_SetLEDs(LED_BANK1, debouncedBumpers);

    ES_Timer_InitTimer(SENSOR_POLL_TIMER, SENSOR_POLL_PERIOD_MS);

    ThisEvent.EventType = ES_INIT;
    if (ES_PostToService(MyPriority, ThisEvent) == TRUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

uint8_t PostSensorService(ES_Event ThisEvent)
{
    return ES_PostToService(MyPriority, ThisEvent);
}

ES_Event RunSensorService(ES_Event ThisEvent)
{
    ES_Event ReturnEvent;
    ReturnEvent.EventType = ES_NO_EVENT;

    switch (ThisEvent.EventType) {
    case ES_INIT:
        ES_Timer_InitTimer(SENSOR_POLL_TIMER, SENSOR_POLL_PERIOD_MS);
        break;

    case ES_TIMEOUT:
        if (ThisEvent.EventParam == SENSOR_POLL_TIMER) {
            // 1. Debounce 4x PORT_X Bumpers (30 ms window)
            uint8_t rawBumpers = Sluggy_ReadBumpersRaw();
            if (rawBumpers == lastRawBumpers) {
                if (bumpStableCount < BUMP_DEBOUNCE_SAMPLES) {
                    bumpStableCount++;
                }
                if ((bumpStableCount == BUMP_DEBOUNCE_SAMPLES) && (rawBumpers != debouncedBumpers)) {
                    uint8_t newlyPressed = rawBumpers & (~debouncedBumpers);
                    ES_Event bumpEvent;

                    debouncedBumpers = rawBumpers;
                    bumpEvent.EventType = (newlyPressed != 0) ? BUMP_PRESSED : BUMP_RELEASED;
                    bumpEvent.EventParam = debouncedBumpers;

                    // Mirror live debounced bumpers onto LED Bank 1 (Red) only
                    Sluggy_SetLEDs(LED_BANK1, debouncedBumpers);

                    TARGET_EVENT_POSTER(bumpEvent);
                }
            } else {
                lastRawBumpers = rawBumpers;
                bumpStableCount = 0;
            }

            // 2. Debounce Z-07 Digital 2 kHz Beacon (20 ms window)
            uint8_t rawBeacon = Sluggy_ReadBeaconDigitalRaw();
            if (rawBeacon == lastRawBeacon) {
                if (beaconStableCount < BEACON_DEBOUNCE_SAMPLES) {
                    beaconStableCount++;
                }
                if ((beaconStableCount == BEACON_DEBOUNCE_SAMPLES) && (rawBeacon != debouncedBeacon)) {
                    ES_Event beaconEvent;

                    debouncedBeacon = rawBeacon;
                    beaconEvent.EventType = debouncedBeacon ? BEACON_FOUND : BEACON_LOST;
                    beaconEvent.EventParam = debouncedBeacon;

                    TARGET_EVENT_POSTER(beaconEvent);
                }
            } else {
                lastRawBeacon = rawBeacon;
                beaconStableCount = 0;
            }

            // 3. Step MG90S feeder servo software ramp every 10 ms tick
            Sluggy_ServiceFeederServo();

            // Restart periodic 10 ms sensor timer
            ES_Timer_InitTimer(SENSOR_POLL_TIMER, SENSOR_POLL_PERIOD_MS);
        }
        break;

    default:
        break;
    }

    return ReturnEvent;
}
