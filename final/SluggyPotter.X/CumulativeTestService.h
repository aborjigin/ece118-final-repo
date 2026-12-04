/****************************************************************************
 * File:   CumulativeTestService.h
 * Description:
 *   Unified ES_Framework bench-test service monitoring ALL Sluggy Potter
 *   sensors & bumpers AND providing an interactive 115200-baud serial menu
 *   to test every individual motor, flywheel, gate servo, and fan:
 *     - 4x Bumpers on PORT_X (FR=X06, FL=X08, RR=X05, RL=X10)
 *     - 2 kHz Beacon Detector (Z-07 digital detect/not-detected)
 *     - 4x Populated Floor Tape Sensors (FL=V5, FR=V7, RL=W3, RR=W5 + spares)
 *     - Dual Top Banner Sensors (V-4 Left, V-8 Right: AIR / TOWER_BRIGHT / BANNER_DARK)
 *     - Optional 24-26 kHz Track Wire (V-3 when HAS_TRACK_WIRE = 1)
 *     - Battery Voltage Monitor (BAT_VOLTAGE)
 *     - Drive L298N #1 (Left ENB=Y12/Y09/Y11, Right ENA=Z06/Z03/Z05)
 *     - Flywheel L298N #2 (Flywheel A ENA=Y10, Flywheel B ENB=X11)
 *     - MG90S Top Gate Servo (Y-07) + dedicated 'v' Start-Angle & Move-Stroke
 *       Calibration Sub-Menu ([1000..2000 us] nudges, 300 ms shot test,
 *       #define export)
 *     - Optional Fan MOSFET (Z-11)
 *
 *   Activate by commenting out `#define COMPETITION_MODE` in ES_Configure.h.
 ****************************************************************************/

#ifndef CUMULATIVE_TEST_SERVICE_H
#define CUMULATIVE_TEST_SERVICE_H

#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitCumulativeTestService(uint8_t Priority);
uint8_t PostCumulativeTestService(ES_Event ThisEvent);
ES_Event RunCumulativeTestService(ES_Event ThisEvent);

#endif /* CUMULATIVE_TEST_SERVICE_H */
