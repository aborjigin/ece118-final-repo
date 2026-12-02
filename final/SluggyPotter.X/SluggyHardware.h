/****************************************************************************
 * File:   SluggyHardware.h
 * Description:
 *   Hardware Abstraction Layer (HAL) and centralized Uno32 pin mapping for
 *   Sluggy Potter and the Philosopher's Slime (ECE-118 Final Project).
 *   Matches the Nov 24 Uno32 Wiring Plan (Drive ENB = Left, ENA = Right)
 *   + V-4 Beacon ADC + 45-deg Servo Guard.
 *
 *   Pin Allocation Summary:
 *     - PORT Z (Drive Right + Beacon Digital + Optional Fan):
 *         Z03: Drive Right IN1 (L298N #1)
 *         Z05: Drive Right IN2 (L298N #1)
 *         Z06: Drive Right ENA PWM (L298N #1)
 *         Z07: 2 kHz Opponent Beacon Digital OUT (3.3V powered, Active-LOW)
 *         Z11: Optional Fan MOSFET Gate (Digital Out, initialized LOW)
 *         (Z10 & Z12 reserved for FTDI Serial UART!)
 *     - PORT Y (Drive Left + Flywheel A PWM + Gate Servo):
 *         Y07: MG90S Top Gate Servo (RC_PORTY07, +5V PDB rail, 45-deg clamped)
 *         Y09: Drive Left IN3 (L298N #1)
 *         Y10: Flywheel A ENA PWM (L298N #2, IN1-IN4 hard-wired opposite spin)
 *         Y11: Drive Left IN4 (L298N #1)
 *         Y12: Drive Left ENB PWM (L298N #1)
 *     - PORT X (4x Bumpers + Flywheel B PWM — NEVER enable LED_BANK2!):
 *         X07: Bumper Front-Right (Active-LOW, 10k pull-up to 3.3V)
 *         X08: Bumper Front-Left  (Active-LOW, 10k pull-up to 3.3V)
 *         X09: Bumper Rear-Right  (Active-LOW, 10k pull-up to 3.3V)
 *         X10: Bumper Rear-Left   (Active-LOW, 10k pull-up to 3.3V)
 *         X11: Flywheel B ENB PWM (L298N #2, RD4 — check JP4 on Uno32!)
 *         (Pull JP7 Bank 2 jumper! Only LED_BANK1 & LED_BANK3 are enabled.)
 *     - PORT V (Analog ADC — Beacon Env + Front Tape + Top Banner):
 *         V03: Optional 24-26 kHz Track Wire Detector (HAS_TRACK_WIRE = 0/1)
 *         V04: 2 kHz Beacon Analog Envelope ADC (range & peak centering)
 *         V05: Floor Tape Front-Left   (AD_PORTV5)
 *         V06: Floor Tape Front-Center (AD_PORTV6, optional spare)
 *         V07: Floor Tape Front-Right  (AD_PORTV7)
 *         V08: Top Banner Tape Sensor  (AD_PORTV8, left-facing at shooter)
 *     - PORT W (Analog ADC — Rear Tape):
 *         W03: Floor Tape Rear-Left    (AD_PORTW3)
 *         W04: Floor Tape Rear-Center  (AD_PORTW4, optional spare)
 *         W05: Floor Tape Rear-Right   (AD_PORTW5)
 ****************************************************************************/

#ifndef SLUGGY_HARDWARE_H
#define SLUGGY_HARDWARE_H

#include <stdint.h>

/*******************************************************************************
 * FEATURE TOGGLES                                                             *
 ******************************************************************************/
// Set to 1 if you add the 24-26 kHz Track Wire detector circuit on PORT V-3;
// set to 0 for track-wire-free optical tower/banner notch detection on V-8.
#define HAS_TRACK_WIRE          0

// Enable only populated floor tape sensors so floating pins never fire events.
// Currently 2 Front (V-5, V-7) + 2 Rear (W-3, W-5) are wired.
#define TAPE_FL_MASK            (1 << 0)    /* V05: Front-Left   */
#define TAPE_FC_MASK            (1 << 1)    /* V06: Front-Center (spare) */
#define TAPE_FR_MASK            (1 << 2)    /* V07: Front-Right  */
#define TAPE_RL_MASK            (1 << 3)    /* W03: Rear-Left    */
#define TAPE_RC_MASK            (1 << 4)    /* W04: Rear-Center  (spare) */
#define TAPE_RR_MASK            (1 << 5)    /* W05: Rear-Right   */
#define TAPE_FRONT_MASK         (TAPE_FL_MASK | TAPE_FC_MASK | TAPE_FR_MASK)
#define TAPE_REAR_MASK          (TAPE_RL_MASK | TAPE_RC_MASK | TAPE_RR_MASK)
#define NUM_TAPE_SENSORS        6

#define TAPE_ENABLED_MASK       (TAPE_FL_MASK | TAPE_FR_MASK | TAPE_RL_MASK | TAPE_RR_MASK)

/*******************************************************************************
 * PIN ASSIGNMENTS (Matched to Nov 24 Wiring Diagram)                         *
 ******************************************************************************/

// --- Drive H-Bridge (L298N #1: ENB = Left Wheel, ENA = Right Wheel) ---
#define LEFT_MOTOR_PWM          PWM_PORTY12
#define LEFT_MOTOR_IN3_TRIS     PORTY09_TRIS
#define LEFT_MOTOR_IN3_LAT      PORTY09_LAT
#define LEFT_MOTOR_IN4_TRIS     PORTY11_TRIS
#define LEFT_MOTOR_IN4_LAT      PORTY11_LAT

#define RIGHT_MOTOR_PWM         PWM_PORTZ06
#define RIGHT_MOTOR_IN1_TRIS    PORTZ03_TRIS
#define RIGHT_MOTOR_IN1_LAT     PORTZ03_LAT
#define RIGHT_MOTOR_IN2_TRIS    PORTZ05_TRIS
#define RIGHT_MOTOR_IN2_LAT     PORTZ05_LAT

// --- Flywheel H-Bridge (L298N #2, IN1-IN4 hard-wired for opposite spin) ---
#define SHOOTER_LEFT_PWM        PWM_PORTY10
#define SHOOTER_RIGHT_PWM       PWM_PORTX11

// --- MG90S Top Gate Servo (Y-07) — STRICT 45-DEGREE TRAVEL LIMIT ---
// Over-rotating beyond 45 deg stalls against the 3D-printed ball chute.
// Across [1000..2000 us] (~90-100 deg total), 45 deg = ~450 us delta.
// All calls to Sluggy_SetFeederServo() are hard-clamped to [GATE_MIN_SAFE_US..GATE_MAX_SAFE_US].
#define FEEDER_SERVO_PIN        RC_PORTY07
#define GATE_HOLD_US            1500    /* Closed / holding ball stack */
#define GATE_MAX_DELTA_US       450     /* Strict 45-degree max stroke */
#define GATE_FEED_US            (GATE_HOLD_US + GATE_MAX_DELTA_US)  /* 1950 us = 45 deg open */
#define GATE_WIGGLE_US          (GATE_HOLD_US + 50)                 /* 1550 us (~5 deg) anti-jam */
#define GATE_MIN_SAFE_US        GATE_HOLD_US
#define GATE_MAX_SAFE_US        GATE_FEED_US

// Aliases for compatibility across HSMs and test services
#define FEEDER_HOLD_PULSE       GATE_HOLD_US
#define FEEDER_RELEASE_PULSE    GATE_FEED_US

// --- Bumper Switches x4 (PORT_X, swapped per Amber Nov 24) ---
// External 10k pull-ups to 3.3V, COM -> GND, Active-LOW.
// IMPORTANT: Pull JP7 Bank 2 jumper on Uno32 I/O board!
#define BUMP_FR_TRIS            PORTX07_TRIS
#define BUMP_FR_BIT             PORTX07_BIT
#define BUMP_FL_TRIS            PORTX08_TRIS
#define BUMP_FL_BIT             PORTX08_BIT
#define BUMP_RR_TRIS            PORTX09_TRIS
#define BUMP_RR_BIT             PORTX09_BIT
#define BUMP_RL_TRIS            PORTX10_TRIS
#define BUMP_RL_BIT             PORTX10_BIT
#define BUMP_ACTIVE_LOW         1

#define BUMP_FL_MASK            (1 << 0)
#define BUMP_FR_MASK            (1 << 1)
#define BUMP_RL_MASK            (1 << 2)
#define BUMP_RR_MASK            (1 << 3)
#define BUMP_FRONT_MASK         (BUMP_FL_MASK | BUMP_FR_MASK)
#define BUMP_REAR_MASK          (BUMP_RL_MASK | BUMP_RR_MASK)

// --- 2 kHz Opponent IR Beacon Detector (Coaxial Left) ---
#define BEACON_DIG_TRIS         PORTZ07_TRIS
#define BEACON_DIG_BIT          PORTZ07_BIT
#define BEACON_ACTIVE_LOW       1       /* 1 if Z-07 goes LOW when 2 kHz beacon detected */
#define BEACON_AD_PIN           AD_PORTV4

// --- Optional Fan MOSFET (PORT Z-11) ---
#define FAN_GATE_TRIS           PORTZ11_TRIS
#define FAN_GATE_LAT            PORTZ11_LAT

// --- Analog Tape, Top Banner & Optional Track Wire Pins ---
#define TRACK_WIRE_AD_PIN       AD_PORTV3   /* Optional spare (HAS_TRACK_WIRE) */
#define TAPE_FL_AD_PIN          AD_PORTV5
#define TAPE_FC_AD_PIN          AD_PORTV6   /* Spare center */
#define TAPE_FR_AD_PIN          AD_PORTV7
#define BANNER_AD_PIN           AD_PORTV8   /* Top-deck left-facing banner sensor */

#define TAPE_RL_AD_PIN          AD_PORTW3
#define TAPE_RC_AD_PIN          AD_PORTW4   /* Spare center */
#define TAPE_RR_AD_PIN          AD_PORTW5

/*******************************************************************************
 * CALIBRATED THRESHOLDS & SHOOTER PRESETS (Tune on Quarter-Field!)          *
 ******************************************************************************/
// Floor Black Tape Sensors (TCRT5000 / reflective module: Dark = higher ADC)
#define TAPE_DARK_IS_HIGH           1
#define TAPE_HIGH_THRESH            600     /* >= 600 -> on black tape */
#define TAPE_LOW_THRESH             450     /* <= 450 -> on white floor */

// Top Banner Sensor (V-8, left-facing at 1.5"-3.5" overhang distance):
// Open air & black vertical banner = LOW reflection (HIGH ADC when DARK_IS_HIGH=1).
// Orange/white Slime Tower body = HIGH reflection (LOW ADC).
#define BANNER_DARK_IS_HIGH         1
#define TOWER_BRIGHT_ENTER_THRESH   420     /* Signal drops below 420 -> Tower body seen */
#define TOWER_BRIGHT_EXIT_THRESH    520     /* Signal rises above 520 -> Left bright body */
#define BANNER_DARK_ENTER_THRESH    580     /* On tower: rises >= 580 -> Black banner stripe */
#define BANNER_DARK_EXIT_THRESH     480     /* Drops <= 480 -> Back onto bright tower face */
#define BANNER_CENTER_TRIM_MS       0       /* Signed ms trim (+fwd / -rev) from V-8 sensor center to red shooter chute centerline */

// Opponent Beacon ADC Range Estimation (V-4 envelope 0-1023)
#define BEACON_MIN_ADC              180     /* Minimum V-4 signal considered real beacon */
#define BEACON_SHOOTABLE_ADC        220     /* Below this = too far (>4.5 ft), close gap! */
#define BEACON_FAR_ADC              250     /* Maps to OPP_PWM_FAR */
#define BEACON_CLOSE_ADC            850     /* Maps to OPP_PWM_CLOSE */
#define OPP_PWM_FAR                 88      /* (%) High speed for far opponent shots */
#define OPP_PWM_CLOSE               55      /* (%) Lower speed so close shots hit body */
#define TOWER_SHOOTER_PWM           82      /* (%) Calibrated speed for 10" tower hole */

// Optional 24-26 kHz Track Wire Detector (V-3)
#define TRACK_WIRE_HIGH_THRESH      450
#define TRACK_WIRE_LOW_THRESH       300

/*******************************************************************************
 * PUBLIC FUNCTION PROTOTYPES                                                  *
 ******************************************************************************/

/**
 * @brief Initializes all Uno32 peripherals for Sluggy Potter:
 *        AD, PWM, RC_Servo, Digital I/O, and LED_BANK1 | LED_BANK3 ONLY.
 */
void Sluggy_Init(void);

/**
 * @brief Sets Left/Right drive motor speeds (-100 to +100%; 0 = coast).
 */
void Sluggy_SetLeftMotor(int8_t speed);
void Sluggy_SetRightMotor(int8_t speed);
void Sluggy_Drive(int8_t leftSpeed, int8_t rightSpeed);
void Sluggy_StopMotors(void);

/**
 * @brief Sets dual counter-rotating flywheel PWMs (0 to 100%).
 *        Direction is hard-wired on L298N #2.
 */
void Sluggy_SetDualShooterPower(uint8_t leftPercent, uint8_t rightPercent);
void Sluggy_SetLauncherPower(uint8_t percent);

/**
 * @brief Maps V-4 peak beacon ADC to range-compensated opponent flywheel PWM (%).
 */
uint8_t Sluggy_ComputeOpponentShooterPwm(uint16_t peakAdc);

/**
 * @brief Commands MG90S gate servo on Y-07, strictly clamped to 45-degree span
 *        [GATE_MIN_SAFE_US..GATE_MAX_SAFE_US].
 */
void Sluggy_SetFeederServo(uint16_t pulseUs);

/**
 * @brief Optional fan MOSFET control on Z-11 (1 = ON, 0 = OFF).
 */
void Sluggy_SetFan(uint8_t on);

/**
 * @brief Reads raw 4-bit bumper state (1 = pressed, 0 = released).
 *        Bits: [3:RR(X10? No: X09), 2:RL(X10), 1:FR(X07), 0:FL(X08)]
 *        Matches BUMP_FL_MASK..BUMP_RR_MASK.
 */
uint8_t Sluggy_ReadBumpersRaw(void);

/**
 * @brief Reads raw digital 2 kHz beacon detector on Z-07 (1 = detected, 0 = clear).
 */
uint8_t Sluggy_ReadBeaconDigitalRaw(void);

/**
 * @brief Reads 10-bit ADC values (0-1023) for analog sensors.
 */
uint16_t Sluggy_ReadBeaconADC(void);
uint16_t Sluggy_ReadBanner(void);
uint16_t Sluggy_ReadTrackWire(void);
uint16_t Sluggy_ReadTapeSensor(uint16_t adPin);
uint16_t Sluggy_ReadBatteryRaw(void);

/**
 * @brief Sets LED_BANK1 (Red) or LED_BANK3 (Green). Ignores LED_BANK2 so
 *        PORT_X bumper inputs (X-07..X-10) are never overwritten.
 */
void Sluggy_SetLEDs(uint8_t bank, uint8_t pattern);

#endif /* SLUGGY_HARDWARE_H */
