// Debounce the bumpers and the beacon.

#ifndef SENSOR_SERVICE_H
#define SENSOR_SERVICE_H

#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSensorService(uint8_t Priority);
uint8_t PostSensorService(ES_Event ThisEvent);
ES_Event RunSensorService(ES_Event ThisEvent);
uint8_t SensorService_GetBumpers(void);
uint8_t SensorService_GetBeacon(void);

#endif /* SENSOR_SERVICE_H */
