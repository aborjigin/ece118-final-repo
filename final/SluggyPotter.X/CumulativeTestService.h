/****************************************************************************
 * File:   CumulativeTestService.h
 * Description:
 *   Unified ES_Framework bench-test service monitoring ALL Sluggy Potter
 *   sensors & bumpers (Nov 24 Wiring Plan + V-4 Beacon ADC) with motors OFF:
 *     - 4x Bumpers on PORT_X (FR=X07, FL=X08, RR=X09, RL=X10)
 *     - 2 kHz Beacon Detector (Z-07 digital + V-4 analog ADC + range PWM est.)
 *     - 4x Populated Floor Tape Sensors (FL=V5, FR=V7, RL=W3, RR=W5 + spares)
 *     - Top Banner Optical Sensor (V-8: AIR / TOWER_BRIGHT / BANNER_DARK)
 *     - Optional 24-26 kHz Track Wire (V-3 when HAS_TRACK_WIRE = 1)
 *     - Battery Voltage Monitor (BAT_VOLTAGE)
 *
 *   Activate by uncommenting `#define BENCH_TEST_ALL` in ES_Configure.h.
 ****************************************************************************/

#ifndef CUMULATIVE_TEST_SERVICE_H
#define CUMULATIVE_TEST_SERVICE_H

#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitCumulativeTestService(uint8_t Priority);
uint8_t PostCumulativeTestService(ES_Event ThisEvent);
ES_Event RunCumulativeTestService(ES_Event ThisEvent);

#endif /* CUMULATIVE_TEST_SERVICE_H */
