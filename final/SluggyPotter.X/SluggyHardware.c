/****************************************************************************
 * File:   SluggyHardware.c
 * Description:
 *   Hardware Abstraction Layer implementation for Sluggy Potter (Nov 24
 *   Uno32 wiring map + V-4 beacon ADC + strict 45-deg MG90S gate clamp).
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

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

void Sluggy_Init(void)
{
    unsigned int adPins = BEACON_AD_PIN | BANNER_AD_PIN;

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
    Sluggy_SetLauncherPower(0);

    // 4. Initialize RC Servo (Timer 4) for MG90S Top Gate (Y-07) clamped to 45 deg
    RC_Init();
    RC_AddPins(FEEDER_SERVO_PIN);
    Sluggy_SetFeederServo(GATE_HOLD_US);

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
    LED_AddBanks(LED_BANK1 | LED_BANK3);
    LED_SetBank(LED_BANK1, 0x00);
    LED_SetBank(LED_BANK3, 0x00);
}

void Sluggy_SetLeftMotor(int8_t speed)
{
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

void Sluggy_SetDualShooterPower(uint8_t leftPercent, uint8_t rightPercent)
{
    if (leftPercent > 100) {
        leftPercent = 100;
    }
    if (rightPercent > 100) {
        rightPercent = 100;
    }
    // Flywheel L298N #2 IN1-IN4 are hard-wired on hardware for opposite spin
    PWM_SetDutyCycle(SHOOTER_LEFT_PWM,  (uint16_t)leftPercent  * (MAX_PWM / 100));
    PWM_SetDutyCycle(SHOOTER_RIGHT_PWM, (uint16_t)rightPercent * (MAX_PWM / 100));
}

void Sluggy_SetLauncherPower(uint8_t percent)
{
    Sluggy_SetDualShooterPower(percent, percent);
}

uint8_t Sluggy_ComputeOpponentShooterPwm(uint16_t peakAdc)
{
    int32_t pwm;

    if (peakAdc <= BEACON_FAR_ADC) {
        pwm = OPP_PWM_FAR;
    } else if (peakAdc >= BEACON_CLOSE_ADC) {
        pwm = OPP_PWM_CLOSE;
    } else {
        pwm = (int32_t)OPP_PWM_FAR -
              (((int32_t)(peakAdc - BEACON_FAR_ADC) * (int32_t)(OPP_PWM_FAR - OPP_PWM_CLOSE)) /
               (int32_t)(BEACON_CLOSE_ADC - BEACON_FAR_ADC));
    }

    if (pwm < 55) {
        pwm = 55;
    } else if (pwm > 90) {
        pwm = 90;
    }
    return (uint8_t)pwm;
}

void Sluggy_SetFeederServo(uint16_t pulseUs)
{
    // Strict hardware-level 45-degree protection clamp
    if (pulseUs < GATE_MIN_SAFE_US) {
        pulseUs = GATE_MIN_SAFE_US;
    } else if (pulseUs > GATE_MAX_SAFE_US) {
        pulseUs = GATE_MAX_SAFE_US;
    }

    if (pulseUs < MINPULSE) {
        pulseUs = MINPULSE;
    } else if (pulseUs > MAXPULSE) {
        pulseUs = MAXPULSE;
    }

    RC_SetPulseTime(FEEDER_SERVO_PIN, pulseUs);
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

uint16_t Sluggy_ReadBeaconADC(void)
{
    return (uint16_t)AD_ReadADPin(BEACON_AD_PIN);
}

uint16_t Sluggy_ReadBanner(void)
{
    return (uint16_t)AD_ReadADPin(BANNER_AD_PIN);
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

void Sluggy_SetLEDs(uint8_t bank, uint8_t pattern)
{
    // Guard against ever driving Bank 2 pins (X-07..X-10 belong to Bumpers!)
    if ((bank != LED_BANK1) && (bank != LED_BANK3)) {
        return;
    }
    LED_SetBank(bank, pattern & 0x0F);
}
