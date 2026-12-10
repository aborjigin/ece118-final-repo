// Debounce the bumpers and the beacon every 10 ms.

#include "BOARD.h"
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "LED.h"
#include "SluggyHardware.h"
#include "SensorService.h"
#include TARGET_EVENT_HEADER

#define SENSOR_POLL_PERIOD_MS       10  /* 100 Hz polling rate */
#define BUMP_DEBOUNCE_SAMPLES       3   /* 30 ms stable window for bumpers */
#define BEACON_DEBOUNCE_SAMPLES     4   /* 40 ms stable window for Z-07 beacon */

static uint8_t MyPriority;

static uint8_t debouncedBumpers = 0x00;
static uint8_t lastRawBumpers   = 0x00;
static uint8_t bumpStableCount  = 0;

static uint8_t debouncedBeacon  = 0;
static uint8_t lastRawBeacon    = 0;
static uint8_t beaconStableCount = 0;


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

    // Seed the debounce without posting a startup event.
    debouncedBumpers = Sluggy_ReadBumpersRaw();
    lastRawBumpers   = debouncedBumpers;
    bumpStableCount  = 0;

    debouncedBeacon   = Sluggy_ReadBeaconDigitalRaw();
    lastRawBeacon     = debouncedBeacon;
    beaconStableCount = 0;

    // Show bumpers on LED bank 1.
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
            // Debounce the bumpers.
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

                    // Show bumpers on LED bank 1.
                    Sluggy_SetLEDs(LED_BANK1, debouncedBumpers);

                    TARGET_EVENT_POSTER(bumpEvent);
                }
            } else {
                lastRawBumpers = rawBumpers;
                bumpStableCount = 0;
            }

            // Debounce the beacon.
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

            // Step the gate servo.
            Sluggy_ServiceFeederServo();

            // Poll again in 10 ms.
            ES_Timer_InitTimer(SENSOR_POLL_TIMER, SENSOR_POLL_PERIOD_MS);
        }
        break;

    default:
        break;
    }

    return ReturnEvent;
}
