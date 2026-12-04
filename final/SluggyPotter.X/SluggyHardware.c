/****************************************************************************
 * File:   SluggyHardware.c
 * Description:
 *   Hardware Abstraction Layer implementation for Sluggy Potter (Nov 24
 *   Uno32 wiring map + Digital Z-07 Beacon + Dual Top Banner Sensors V-4/V-8
 *   + strict 45-deg MG90S gate clamp).
 ****************************************************************************/

#include <xc.h>
#include "BOARD.h"
#include "AD.h"
#include "IO_Ports.h"
#include "pwm.h"
#include "RC_Servo.h"
#include "LED.h"
#include "SluggyHardware.h"

/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static int8_t  currentLeftSpeed     = 0;
static int8_t  currentRightSpeed    = 0;
static uint8_t  leftShooterScalePct  = SHOOTER_LEFT_SCALE_PCT;
static uint8_t  rightShooterScalePct = SHOOTER_RIGHT_SCALE_PCT;
static uint16_t servoCurrentUs       = GATE_HOLD_US;
static uint16_t servoTargetUs        = GATE_HOLD_US;
static uint16_t servoOpenStepUs      = GATE_OPEN_STEP_US_10MS;
static uint16_t servoCloseStepUs     = GATE_CLOSE_STEP_US_10MS;

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

static uint16_t SpeedToDuty(int8_t speed)
{
    int16_t mag = (speed < 0) ? -speed : speed;
    if (mag > 100) {
        mag = 100;
    }
    return (uint16_t)(mag * (MAX_PWM / 100));
}

static uint16_t PercentToScaledDuty(uint8_t percent, uint8_t scalePct)
{
    uint32_t duty;
    if (percent > 100U) {
        percent = 100U;
    }
    duty = ((uint32_t)percent * (uint32_t)scalePct * (uint32_t)(MAX_PWM / 100U) + 50U) / 100U;
    if (duty > MAX_PWM) {
        duty = MAX_PWM;
    }
    return (uint16_t)duty;
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

void Sluggy_Init(void)
{
    unsigned int adPins = BANNER_LEFT_AD_PIN;
#if HAS_BANNER_RIGHT
    adPins |= BANNER_RIGHT_AD_PIN;
#endif

#if (TAPE_ENABLED_MASK & TAPE_FL_MASK)
    adPins |= TAPE_FL_AD_PIN;
#endif
#if (TAPE_ENABLED_MASK & TAPE_FC_MASK)
    adPins |= TAPE_FC_AD_PIN;
#endif
#if (TAPE_ENABLED_MASK & TAPE_FR_MASK)
    adPins |= TAPE_FR_AD_PIN;
#endif
#if (TAPE_ENABLED_MASK & TAPE_RL_MASK)
    adPins |= TAPE_RL_AD_PIN;
#endif
#if (TAPE_ENABLED_MASK & TAPE_RC_MASK)
    adPins |= TAPE_RC_AD_PIN;
#endif
#if (TAPE_ENABLED_MASK & TAPE_RR_MASK)
    adPins |= TAPE_RR_AD_PIN;
#endif
#if HAS_TRACK_WIRE
    adPins |= TRACK_WIRE_AD_PIN;
#endif

    // 1. Initialize ADC and register active analog channels
    AD_Init();
    AD_AddPins(adPins);

    // 2. Initialize PWM (Timer 2) for Drive L298N #1 and Flywheel L298N #2
    PWM_Init();
    PWM_SetFrequency(PWM_DEFAULT_FREQUENCY);
    PWM_AddPins(LEFT_MOTOR_PWM | RIGHT_MOTOR_PWM | SHOOTER_LEFT_PWM | SHOOTER_RIGHT_PWM);

    // 3. Configure Drive H-Bridge direction pins as outputs (coast LOW)
    LEFT_MOTOR_IN3_TRIS  = 0;
    LEFT_MOTOR_IN4_TRIS  = 0;
    RIGHT_MOTOR_IN1_TRIS = 0;
    RIGHT_MOTOR_IN2_TRIS = 0;
    Sluggy_StopMotors();
    leftShooterScalePct  = SHOOTER_LEFT_SCALE_PCT;
    rightShooterScalePct = SHOOTER_RIGHT_SCALE_PCT;
    Sluggy_SetLauncherPower(0);

    // 4. Initialize RC Servo (Timer 4) for MG90S Top Gate (Y-07) clamped to 45 deg
    RC_Init();
    RC_AddPins(FEEDER_SERVO_PIN);
    servoCurrentUs   = GATE_HOLD_US;
    servoTargetUs    = GATE_HOLD_US;
    servoOpenStepUs  = GATE_OPEN_STEP_US_10MS;
    servoCloseStepUs = GATE_CLOSE_STEP_US_10MS;
    RC_SetPulseTime(FEEDER_SERVO_PIN, GATE_HOLD_US);

    // 5. Configure 4x Bumpers on PORT_X as Digital Inputs (X-07..X-10)
    BUMP_FR_TRIS = 1;
    BUMP_FL_TRIS = 1;
    BUMP_RR_TRIS = 1;
    BUMP_RL_TRIS = 1;

    // 6. Configure 2 kHz Beacon Digital Input (Z-07) and Optional Fan Gate (Z-11)
    BEACON_DIG_TRIS = 1;
    FAN_GATE_TRIS   = 0;
    FAN_GATE_LAT    = 0;

    // 7. CRITICAL: Enable ONLY LED_BANK1 (Red) and LED_BANK3 (Green).
    //    NEVER enable Bank 2, because Bank 2 shares pins X-07..X-10 with Bumpers!
    LED_Init();
    //LED_AddBanks(LED_BANK1 | LED_BANK3);
    LED_AddBanks(LED_BANK1);
    LED_SetBank(LED_BANK1, 0x00);
    //LED_SetBank(LED_BANK3, 0x00);
}

void Sluggy_SetLeftMotor(int8_t speed)
{
    currentLeftSpeed = speed;
    if (speed > 0) {
        LEFT_MOTOR_IN3_LAT = 1;
        LEFT_MOTOR_IN4_LAT = 0;
    } else if (speed < 0) {
        LEFT_MOTOR_IN3_LAT = 0;
        LEFT_MOTOR_IN4_LAT = 1;
    } else {
        LEFT_MOTOR_IN3_LAT = 0;
        LEFT_MOTOR_IN4_LAT = 0;
    }
    PWM_SetDutyCycle(LEFT_MOTOR_PWM, SpeedToDuty(speed));
}

void Sluggy_SetRightMotor(int8_t speed)
{
    currentRightSpeed = speed;
    if (speed > 0) {
        RIGHT_MOTOR_IN1_LAT = 1;
        RIGHT_MOTOR_IN2_LAT = 0;
    } else if (speed < 0) {
        RIGHT_MOTOR_IN1_LAT = 0;
        RIGHT_MOTOR_IN2_LAT = 1;
    } else {
        RIGHT_MOTOR_IN1_LAT = 0;
        RIGHT_MOTOR_IN2_LAT = 0;
    }
    PWM_SetDutyCycle(RIGHT_MOTOR_PWM, SpeedToDuty(speed));
}

void Sluggy_Drive(int8_t leftSpeed, int8_t rightSpeed)
{
    Sluggy_SetLeftMotor(leftSpeed);
    Sluggy_SetRightMotor(rightSpeed);
}

void Sluggy_StopMotors(void)
{
    Sluggy_SetLeftMotor(0);
    Sluggy_SetRightMotor(0);
}

uint8_t Sluggy_IsBackingUp(void)
{
    return (uint8_t)((currentLeftSpeed <= 0) && (currentRightSpeed <= 0) &&
                     ((currentLeftSpeed < 0) || (currentRightSpeed < 0)));
}

void Sluggy_SetDualShooterPower(uint8_t leftPercent, uint8_t rightPercent)
{
    // Flywheel L298N #2 IN1-IN4 are hard-wired on hardware for opposite spin.
    // Apply per-flywheel trim to equalize Left (1.8 ohm) and Right (2.3 ohm) RPM.
    PWM_SetDutyCycle(SHOOTER_LEFT_PWM,  PercentToScaledDuty(leftPercent,  leftShooterScalePct));
    PWM_SetDutyCycle(SHOOTER_RIGHT_PWM, PercentToScaledDuty(rightPercent, rightShooterScalePct));
}

void Sluggy_SetLauncherPower(uint8_t percent)
{
    Sluggy_SetDualShooterPower(percent, percent);
}

void Sluggy_SetShooterTrim(uint8_t leftScalePct, uint8_t rightScalePct)
{
    if (leftScalePct < 40U) {
        leftScalePct = 40U;
    } else if (leftScalePct > 100U) {
        leftScalePct = 100U;
    }
    if (rightScalePct < 40U) {
        rightScalePct = 40U;
    } else if (rightScalePct > 100U) {
        rightScalePct = 100U;
    }
    leftShooterScalePct  = leftScalePct;
    rightShooterScalePct = rightScalePct;
}

uint8_t Sluggy_GetLeftShooterTrim(void)
{
    return leftShooterScalePct;
}

uint8_t Sluggy_GetRightShooterTrim(void)
{
    return rightShooterScalePct;
}

void Sluggy_SetFeederServo(uint16_t pulseUs)
{
    // Strict hardware-level 45-degree protection clamp
    if (pulseUs < GATE_MIN_SAFE_US) {
        pulseUs = GATE_MIN_SAFE_US;
    } else if (pulseUs > GATE_MAX_SAFE_US) {
        pulseUs = GATE_MAX_SAFE_US;
    }

    Sluggy_SetFeederServoTargetRaw(pulseUs);
}

void Sluggy_SetFeederServoTargetRaw(uint16_t pulseUs)
{
    if (pulseUs < MINPULSE) {
        pulseUs = MINPULSE;
    } else if (pulseUs > MAXPULSE) {
        pulseUs = MAXPULSE;
    }

    servoTargetUs = pulseUs;
}

void Sluggy_ServiceFeederServo(void)
{
    uint16_t step;

    if (servoCurrentUs == servoTargetUs) {
        return;
    }

    if (servoTargetUs < servoCurrentUs) {
        /* Moving lower pulse width = opening gate toward GATE_FEED_US */
        step = (servoOpenStepUs > 0U) ? servoOpenStepUs : 1U;
        if ((uint16_t)(servoCurrentUs - servoTargetUs) <= step) {
            servoCurrentUs = servoTargetUs;
        } else {
            servoCurrentUs = (uint16_t)(servoCurrentUs - step);
        }
    } else {
        /* Moving higher pulse width = backstroke / closing toward GATE_HOLD_US */
        step = (servoCloseStepUs > 0U) ? servoCloseStepUs : 1U;
        if ((uint16_t)(servoTargetUs - servoCurrentUs) <= step) {
            servoCurrentUs = servoTargetUs;
        } else {
            servoCurrentUs = (uint16_t)(servoCurrentUs + step);
        }
    }

    RC_SetPulseTime(FEEDER_SERVO_PIN, servoCurrentUs);
}

void Sluggy_SetFeederServoSpeeds(uint16_t openStepUs10ms, uint16_t closeStepUs10ms)
{
    if (openStepUs10ms < 1U) {
        openStepUs10ms = 1U;
    } else if (openStepUs10ms > MAXPULSE) {
        openStepUs10ms = MAXPULSE;
    }

    if (closeStepUs10ms < 1U) {
        closeStepUs10ms = 1U;
    } else if (closeStepUs10ms > MAXPULSE) {
        closeStepUs10ms = MAXPULSE;
    }

    servoOpenStepUs  = openStepUs10ms;
    servoCloseStepUs = closeStepUs10ms;
}

uint16_t Sluggy_GetFeederOpenStep(void)
{
    return servoOpenStepUs;
}

uint16_t Sluggy_GetFeederCloseStep(void)
{
    return servoCloseStepUs;
}

uint16_t Sluggy_GetFeederServoCurrentUs(void)
{
    return servoCurrentUs;
}

void Sluggy_SetFan(uint8_t on)
{
    FAN_GATE_LAT = (on != 0) ? 1 : 0;
}

uint8_t Sluggy_ReadBumpersRaw(void)
{
    uint8_t mask = 0;
#if BUMP_ACTIVE_LOW
    if (!BUMP_FL_BIT) mask |= BUMP_FL_MASK;
    if (!BUMP_FR_BIT) mask |= BUMP_FR_MASK;
    if (!BUMP_RL_BIT) mask |= BUMP_RL_MASK;
    if (!BUMP_RR_BIT) mask |= BUMP_RR_MASK;
#else
    if (BUMP_FL_BIT) mask |= BUMP_FL_MASK;
    if (BUMP_FR_BIT) mask |= BUMP_FR_MASK;
    if (BUMP_RL_BIT) mask |= BUMP_RL_MASK;
    if (BUMP_RR_BIT) mask |= BUMP_RR_MASK;
#endif
    return mask;
}

uint8_t Sluggy_ReadBeaconDigitalRaw(void)
{
#if BEACON_ACTIVE_LOW
    return (BEACON_DIG_BIT == 0) ? 1 : 0;
#else
    return (BEACON_DIG_BIT != 0) ? 1 : 0;
#endif
}

uint16_t Sluggy_ReadBannerLeft(void)
{
    return (uint16_t)AD_ReadADPin(BANNER_LEFT_AD_PIN);
}

uint16_t Sluggy_ReadBannerRight(void)
{
#if HAS_BANNER_RIGHT
    return (uint16_t)AD_ReadADPin(BANNER_RIGHT_AD_PIN);
#else
    return 0;
#endif
}

uint16_t Sluggy_ReadTrackWire(void)
{
#if HAS_TRACK_WIRE
    return (uint16_t)AD_ReadADPin(TRACK_WIRE_AD_PIN);
#else
    return 0;
#endif
}

uint16_t Sluggy_ReadTapeSensor(uint16_t adPin)
{
    return (uint16_t)AD_ReadADPin(adPin);
}

uint16_t Sluggy_ReadBatteryRaw(void)
{
    return (uint16_t)AD_ReadADPin(BAT_VOLTAGE);
}

/*void Sluggy_SetLEDs(uint8_t bank, uint8_t pattern)
{
    // Guard against ever driving Bank 2 pins (X-07..X-10 belong to Bumpers!)
    if ((bank != LED_BANK1) && (bank != LED_BANK3)) {
        return;
    }
    LED_SetBank(bank, pattern & 0x0F);
}*/

void Sluggy_SetLEDs(uint8_t bank, uint8_t pattern)
{
    if (bank == LED_BANK1) {
        LED_SetBank(bank, pattern & 0x0F);
    }
}
