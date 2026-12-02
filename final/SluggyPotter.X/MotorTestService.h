/****************************************************************************
 * File:   MotorTestService.h
 * Description:
 *   Actuator bench-test service matching the Nov 24 Wiring Diagram & strict
 *   45-degree MG90S gate servo protection:
 *     - Drive L (L298N #1 ENB): Y-12 (PWM), Y-09 (IN3), Y-11 (IN4)
 *     - Drive R (L298N #1 ENA): Z-06 (PWM), Z-03 (IN1), Z-05 (IN2)
 *     - Flywheels (L298N #2): Y-10 (A PWM) & X-11 (B PWM, hard-wired opposite)
 *     - MG90S Gate Servo:    Y-07 (clamped 45 deg: 1500..1950 us)
 *
 *   Serial Keybinds (115200 baud):
 *     - 's' / 'S' : Toggle Drive (Fwd/Rev + speeds) & Dual Flywheel cycle
 *     - 'r' / 'R' : Toggle MG90S Gate Servo 1500 us <-> 1950 us (exact 45 deg)
 *     - 'w' / 'W' : Toggle continuous MG90S sweep (1500 <-> 1950 us)
 *     - 'a' / 'd' : Nudge MG90S -50 us / +50 us inside [1500..1950 us]
 *     - 'x' / ' ' : Emergency STOP (all motors 0%, servo -> 1500 us)
 *
 *   Activate by uncommenting `#define BENCH_TEST_MOTORS` in ES_Configure.h.
 ****************************************************************************/

#ifndef MOTOR_TEST_SERVICE_H
#define MOTOR_TEST_SERVICE_H

#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitMotorTestService(uint8_t Priority);
uint8_t PostMotorTestService(ES_Event ThisEvent);
ES_Event RunMotorTestService(ES_Event ThisEvent);

#endif /* MOTOR_TEST_SERVICE_H */
