/****************************************************************************
 * File:   SluggyHardware.h
 * Description:
 *   Hardware Abstraction Layer (HAL) and centralized Uno32 pin mapping for
 *   Sluggy Potter and the Philosopher's Slime (ECE-118 Final Project).
 *   Matches the Nov 24 Uno32 Wiring Plan (Drive ENB = Left, ENA = Right)
 *   + Digital-only 2 kHz Beacon (Z-07) + Dual Top Banner Sensors (V-4 & V-8)
 *   + 45-deg Servo Guard.
 *
 *   Pin Allocation Summary:
 *     - PORT Z (Drive Right + Beacon Digital + Optional Fan):
 *         Z03: Drive Right IN1 (L298N #1)
 *         Z05: Drive Right IN2 (L298N #1)
 *         Z06: Drive Right ENA PWM (L298N #1)
 *         Z07: 2 kHz Opponent Beacon Digital OUT (3.3V powered, active high)
 *         Z11: Optional Fan MOSFET Gate (Digital Out, initialized LOW)
 *         (Z10 & Z12 reserved for FTDI Serial UART!)
 *     - PORT Y (Drive Left + Flywheel A PWM + Gate Servo):
 *         Y07: MG90S Top Gate Servo (RC_PORTY07, +5V PDB rail, start=2000, open=1400 us)
 *         Y09: Drive Left IN3 (L298N #1)
 *         Y10: Flywheel A ENA PWM (L298N #2, IN1-IN4 hard-wired opposite spin)
 *         Y11: Drive Left IN4 (L298N #1)
 *         Y12: Drive Left ENB PWM (L298N #1)
 *     - PORT X (4x Bumpers + Flywheel B PWM):
 *         X05: Bumper Rear-Right  (Active-LOW, 10k pull-up to 3.3V, LED bank 3)
 *         X06: Bumper Front-Right (Active-LOW, 10k pull-up to 3.3V, LED bank 3)
 *         X08: Bumper Front-Left  (Active-LOW, 10k pull-up to 3.3V, LED bank 2, no CN)
 *         X10: Bumper Rear-Left   (Active-LOW, 10k pull-up to 3.3V, LED bank 2)
 *         X11: Flywheel B ENB PWM (L298N #2, RD4 — check JP4 on Uno32!)
 *         (Pull JP7. Sluggy_Init enables LED_BANK1 only. X-07 and X-09 are unused.)
 *     - PORT V (Analog ADC — Front Tape + Dual Top Banner):
 *         V03: Optional 24-26 kHz Track Wire Detector (HAS_TRACK_WIRE = 0/1)
 *         V04: Top Banner Left-of-Center Sensor  (AD_PORTV4, Leading CW, near servo)
 *         V05: Floor Tape Front-Left             (AD_PORTV5)
 *         V06: Floor Tape Front-Center           (AD_PORTV6, optional spare)
 *         V07: Floor Tape Front-Right            (AD_PORTV7)
 *         V08: Top Banner Right-of-Center Sensor (AD_PORTV8, Trailing CW)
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
// set to 0 for track-wire-free optical tower/banner notch detection.
#define HAS_TRACK_WIRE          0

// Set to 1 only if a second (Right / V-8) top banner sensor is wired.
// Currently only the single Left banner sensor (V-4, BANNER_LEFT_AD_PIN) is populated.
#define HAS_BANNER_RIGHT        0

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

// --- MG90S Top Gate Servo (Y-07) — CALIBRATED START=2000 us -> OPEN=1400 us ---
// Closed/hold position = 2000 us; Open/feed position = 1400 us (-600 us stroke).
// All calls to Sluggy_SetFeederServo() are hard-clamped to [GATE_MIN_SAFE_US..GATE_MAX_SAFE_US].
#define FEEDER_SERVO_PIN        RC_PORTY07
#define GATE_HOLD_US            2000    /* Start / closed (holding ball stack) */
#define GATE_MAX_DELTA_US       600     /* Calibrated stroke: 2000 -> 1400 us */
#define GATE_FEED_US            (GATE_HOLD_US - GATE_MAX_DELTA_US)  /* 1400 us = open */
#define GATE_WIGGLE_US          (GATE_HOLD_US - 50)                 /* 1950 us anti-jam */
#define GATE_MIN_SAFE_US        GATE_FEED_US                        /* 1400 us */
#define GATE_MAX_SAFE_US        GATE_HOLD_US                        /* 2000 us */
#define GATE_OPEN_STEP_US_10MS  150     /* Fast soft-start push: 150 us / 10 ms (~40 ms, limits servo surge) */
#define GATE_CLOSE_STEP_US_10MS 5       /* Backstroke speed: 5 us / 10 ms (~1200 ms slow close) */

// Aliases for compatibility across HSMs and test services
#define FEEDER_HOLD_PULSE       GATE_HOLD_US
#define FEEDER_RELEASE_PULSE    GATE_FEED_US

// --- Bumper Switches x4 (PORT_X) ---
// FR X-06, FL X-08, RR X-05, RL X-10. External 10k pull-ups to 3.3V, COM -> GND, Active-LOW.
// Pull JP7: FL (X-08) and RL (X-10) are LED bank 2. FR (X-06) and RR (X-05) are LED bank 3.
#define BUMP_FR_TRIS            PORTX06_TRIS
#define BUMP_FR_BIT             PORTX06_BIT
#define BUMP_FL_TRIS            PORTX08_TRIS
#define BUMP_FL_BIT             PORTX08_BIT
#define BUMP_RR_TRIS            PORTX05_TRIS
#define BUMP_RR_BIT             PORTX05_BIT
#define BUMP_RL_TRIS            PORTX10_TRIS
#define BUMP_RL_BIT             PORTX10_BIT
#define BUMP_ACTIVE_LOW         1

#define BUMP_FL_MASK            (1 << 0)
#define BUMP_FR_MASK            (1 << 1)
#define BUMP_RL_MASK            (1 << 2)
#define BUMP_RR_MASK            (1 << 3)
#define BUMP_FRONT_MASK         (BUMP_FL_MASK | BUMP_FR_MASK)
#define BUMP_REAR_MASK          (BUMP_RL_MASK | BUMP_RR_MASK)

// --- 2 kHz Opponent IR Beacon Detector (Coaxial Left, Digital Only) ---
#define BEACON_DIG_TRIS         PORTZ07_TRIS
#define BEACON_DIG_BIT          PORTZ07_BIT
#define BEACON_ACTIVE_LOW       0       /* 0: Z-07 goes HIGH when the 2 kHz beacon is detected */

// --- Optional Fan MOSFET (PORT Z-11) ---
#define FAN_GATE_TRIS           PORTZ11_TRIS
#define FAN_GATE_LAT            PORTZ11_LAT

// --- Analog Tape, Dual Top Banner & Optional Track Wire Pins ---
#define TRACK_WIRE_AD_PIN       AD_PORTV3   /* Optional spare (HAS_TRACK_WIRE) */
#define BANNER_LEFT_AD_PIN      AD_PORTV4   /* Left of shooter center (Leading CW, near servo) */
#define TAPE_FL_AD_PIN          AD_PORTV5
#define TAPE_FC_AD_PIN          AD_PORTV6   /* Spare center */
#define TAPE_FR_AD_PIN          AD_PORTV7
#define BANNER_RIGHT_AD_PIN     AD_PORTV8   /* Right of shooter center (Trailing CW) */

#define BANNER_LEFT_MASK        (1 << 0)    /* V04: Left-of-center banner sensor */
#define BANNER_RIGHT_MASK       (1 << 1)    /* V08: Right-of-center banner sensor */
#define BANNER_BOTH_MASK        (BANNER_LEFT_MASK | BANNER_RIGHT_MASK)
#define BANNER_SWAP_LR          0           /* Set to 1 to swap Leading/Trailing direction */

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

// Dual Top Banner Sensors (V-4 Left & V-8 Right, left-facing at 1.5"-3.5" overhang):
// Open air & black vertical banner = LOW reflection (HIGH ADC when DARK_IS_HIGH=1).
// Orange/white Slime Tower body = HIGH reflection (LOW ADC).
#define BANNER_DARK_IS_HIGH         1
#define TOWER_BRIGHT_ENTER_THRESH   420     /* Signal drops below 420 -> Tower body seen */
#define TOWER_BRIGHT_EXIT_THRESH    520     /* Signal rises above 520 -> Left bright body */
#define BANNER_DARK_ENTER_THRESH    580     /* On tower: rises >= 580 -> Black banner stripe */
#define BANNER_DARK_EXIT_THRESH     480     /* Drops <= 480 -> Back onto bright tower face */
#define BANNER_CENTER_TRIM_MS       0       /* Signed ms trim (+fwd / -rev) for narrow-gap fallback */

// Dual Flywheel Presets
#define OPP_SHOOTER_PWM             75      /* (%) Fixed dual flywheel speed for opponent shots */
#define TOWER_SHOOTER_PWM           82      /* (%) Calibrated speed for 10" tower hole */

// Dual Flywheel Speed Balance Trim (%) — compensates Left (Y-10, 1.8 ohm, faster)
// vs Right (X-11, 2.3 ohm, slower) so balls launch straight without sidespin.
// Tune live in the sensor menu (COMPETITION_MODE commented out) with '[' / ']' while running flywheels ('f'), then save here.
#define SHOOTER_LEFT_SCALE_PCT      50      /* Flywheel A (Y-10, 1.8 ohm, faster) scale % */
#define SHOOTER_RIGHT_SCALE_PCT     100     /* Flywheel B (X-11, 2.3 ohm, slower) scale % */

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
 * @brief Returns 1 when drive wheels are commanded in reverse
 *        (both <= 0 and at least one < 0), else 0.
 */
uint8_t Sluggy_IsBackingUp(void);

/**
 * @brief Sets dual counter-rotating flywheel PWMs (0 to 100%) with trim applied.
 *        Direction is hard-wired on L298N #2.
 */
void Sluggy_SetDualShooterPower(uint8_t leftPercent, uint8_t rightPercent);
void Sluggy_SetLauncherPower(uint8_t percent);
void Sluggy_SetShooterTrim(uint8_t leftScalePct, uint8_t rightScalePct);
uint8_t Sluggy_GetLeftShooterTrim(void);
uint8_t Sluggy_GetRightShooterTrim(void);

/**
 * @brief Sets MG90S gate servo target on Y-07 (ramped cleanly by Sluggy_ServiceFeederServo),
 *        strictly clamped to [GATE_MIN_SAFE_US..GATE_MAX_SAFE_US].
 */
void Sluggy_SetFeederServo(uint16_t pulseUs);

/**
 * @brief Sets MG90S gate servo target for bench calibration, clamped to hardware
 *        [MINPULSE..MAXPULSE] rather than competition gate limits.
 */
void Sluggy_SetFeederServoTargetRaw(uint16_t pulseUs);

/**
 * @brief Advances the MG90S feeder servo software ramp by one 10 ms tick.
 */
void Sluggy_ServiceFeederServo(void);

/**
 * @brief Sets MG90S open and backstroke ramp speeds (us per 10 ms tick).
 */
void Sluggy_SetFeederServoSpeeds(uint16_t openStepUs10ms, uint16_t closeStepUs10ms);

/**
 * @brief Returns current MG90S open/close step speeds and instantaneous command (us).
 */
uint16_t Sluggy_GetFeederOpenStep(void);
uint16_t Sluggy_GetFeederCloseStep(void);
uint16_t Sluggy_GetFeederServoCurrentUs(void);

/**
 * @brief Optional fan MOSFET control on Z-11 (1 = ON, 0 = OFF).
 */
void Sluggy_SetFan(uint8_t on);

/**
 * @brief Reads raw 4-bit bumper state (1 = pressed, 0 = released).
 *        Bits: [3:RR(X05), 2:RL(X10), 1:FR(X06), 0:FL(X08)]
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
uint16_t Sluggy_ReadBannerLeft(void);
uint16_t Sluggy_ReadBannerRight(void);
uint16_t Sluggy_ReadTrackWire(void);
uint16_t Sluggy_ReadTapeSensor(uint16_t adPin);
uint16_t Sluggy_ReadBatteryRaw(void);

/**
 * @brief Sets LED_BANK1 (Red). Other banks are ignored so the bumper pins stay inputs.
 *        FL X-08 and RL X-10 are bank 2. FR X-06 and RR X-05 are bank 3.
 */
void Sluggy_SetLEDs(uint8_t bank, uint8_t pattern);

#endif /* SLUGGY_HARDWARE_H */
