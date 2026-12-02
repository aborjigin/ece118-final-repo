/****************************************************************************
 * File:   SensorService.h
 * Description:
 *   ES_Framework periodic polling & debouncing service (Service 1) for:
 *     1. 4x Tactile Bumper Switches on PORT_X (FR=X07, FL=X08, RR=X09, RL=X10)
 *        with a 30 ms (3x 10 ms) debounce window -> BUMP_PRESSED / BUMP_RELEASED.
 *     2. Digital 2 kHz Opponent Beacon Detector on PORT Z-07
 *        with a 20 ms (2x 10 ms) debounce window -> BEACON_FOUND / BEACON_LOST
 *        (EventParam = V-4 analog beacon ADC envelope for range estimation).
 ****************************************************************************/

#ifndef SENSOR_SERVICE_H
#define SENSOR_SERVICE_H

#include "ES_Configure.h"
#include "ES_Events.h"

/**
 * @brief Initializes SensorService and starts SENSOR_POLL_TIMER (10 ms).
 */
uint8_t InitSensorService(uint8_t Priority);

/**
 * @brief Posts an event to SensorService's queue.
 */
uint8_t PostSensorService(ES_Event ThisEvent);

/**
 * @brief Executes SensorService event handler (ES_INIT & SENSOR_POLL_TIMER).
 */
ES_Event RunSensorService(ES_Event ThisEvent);

/**
 * @brief Returns the latest debounced 4-bit bumper mask and digital beacon state.
 */
uint8_t SensorService_GetBumpers(void);
uint8_t SensorService_GetBeacon(void);

#endif /* SENSOR_SERVICE_H */
