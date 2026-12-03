/****************************************************************************
 * File:   CumulativeTestService.c
 * Description:
 *   Cumulative bench-test service for ALL Sluggy Potter sensors & bumpers
 *   PLUS an interactive 115200-baud serial menu to test each drive wheel,
 *   each flywheel (with live Left/Right speed-balance trim), the 45-deg
 *   clamped MG90S gate servo, and optional fan:
 *     - Monitors Bumpers (X-07..X-10), Digital Beacon (Z-07), Floor Tape
 *       (V-5/V-7/W-3/W-5), Dual Top Banner (V-4/V-8), Optional Track Wire
 *       (V-3), and Battery Voltage.
 *     - Logs every incoming sensor/bumper event immediately with timestamp.
 *     - The 1.0 s sensor dashboard is commented out so serial stays on events.
 *     - Polls UART every 50 ms (MOTOR_KEY_TIMER) for single-key actuator tests.
 *     - Mirrors live state ONLY on LED Bank 1 (Red = Bumpers) and Bank 3
 *       (Green = Floor Tape) — NEVER touches Bank 2 (shared with X-07..X-10)!
 ****************************************************************************/

#include <stdio.h>
#include "BOARD.h"
#include "serial.h"
#include "AD.h"
#include "RC_Servo.h"
#include "LED.h"
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SensorService.h"
#include "CumulativeTestService.h"

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define DASHBOARD_PERIOD_MS     1000    /* Print full summary every 1.0 s */
#define KEY_POLL_PERIOD_MS      50      /* Poll serial keyboard every 50 ms */
#define SERVO_SWEEP_PERIOD_MS   800     /* 45-deg sweep toggle period (ms) */
#define SERVO_NUDGE_US          50      /* Safe 50 us (~5 deg) servo nudge */

#define TEST_SPEED_DEFAULT      50      /* Default motor/flywheel test speed (%) */
#define TEST_SPEED_MIN          20      /* Minimum test speed (%) */
#define TEST_SPEED_MAX          100     /* Maximum test speed (%) */
#define TEST_SPEED_STEP         10      /* '+' / '-' speed increment (%) */

#define SHOOTER_TRIM_MIN        40      /* Minimum flywheel balance scale (%) */
#define SHOOTER_TRIM_MAX        100     /* Maximum flywheel balance scale (%) */
#define SHOOTER_TRIM_STEP       2       /* '[' / ']' flywheel balance step (%) */

/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
static uint8_t  MyPriority;
static uint32_t totalEvents = 0;

static uint8_t cachedBumpMask  = 0;
static uint8_t cachedTapeMask  = 0;
static uint8_t cachedBeacon    = 0;
static uint8_t cachedBannerSt  = 0;     /* 0 = AIR/IDLE, 1 = TOWER_BRIGHT, 2 = BANNER_DARK */
static uint8_t cachedTrackWire = 0;

/* Interactive actuator test state (all initialized safely idle) */
static int8_t   leftDir       = 0;      /* -1 = REV, 0 = STOP, +1 = FWD */
static int8_t   rightDir      = 0;      /* -1 = REV, 0 = STOP, +1 = FWD */
static uint8_t  flyAOn        = FALSE;  /* Flywheel A (Left, ENA=Y10, 1.8 ohm) */
static uint8_t  flyBOn        = FALSE;  /* Flywheel B (Right, ENB=X11, 2.3 ohm) */
static uint8_t  testSpeed     = TEST_SPEED_DEFAULT;
static uint8_t  servoSweeping = FALSE;
static uint16_t servoPulseUs  = GATE_HOLD_US;
static uint8_t  fanOn         = FALSE;
static uint8_t  dashboardAuto = TRUE;

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

static uint16_t AdcToMillivolts(uint16_t adcVal)
{
    return (uint16_t)(((uint32_t)adcVal * 3300U) / 1023U);
}

static uint8_t EffectiveFlyPercent(uint8_t cmdPct, uint8_t scalePct)
{
    return (uint8_t)(((uint16_t)cmdPct * (uint16_t)scalePct + 50U) / 100U);
}

static const char *BannerStateStr(uint8_t state)
{
    if (state == 2) return "BANNER_DARK";
    if (state == 1) return "TOWER_BRIGHT";
    return "AIR/IDLE";
}

static void RefreshLEDs(void)
{
    // Pack populated 4 floor sensors (FL, FR, RL, RR) into 4 green LEDs
    uint8_t tapeLeds = 0;
    if (cachedTapeMask & TAPE_FL_MASK) tapeLeds |= (1 << 0);
    if (cachedTapeMask & TAPE_FR_MASK) tapeLeds |= (1 << 1);
    if (cachedTapeMask & TAPE_RL_MASK) tapeLeds |= (1 << 2);
    if (cachedTapeMask & TAPE_RR_MASK) tapeLeds |= (1 << 3);

    // NEVER touch Bank 2 (X-07..X-10 belong to bumpers!)
    Sluggy_SetLEDs(LED_BANK1, cachedBumpMask & 0x0F);
    Sluggy_SetLEDs(LED_BANK3, tapeLeds);
}

static void ApplyActuatorOutputs(void)
{
    int8_t  cmdLeft  = (int8_t)(leftDir  * (int8_t)testSpeed);
    int8_t  cmdRight = (int8_t)(rightDir * (int8_t)testSpeed);
    uint8_t cmdFlyA  = flyAOn ? testSpeed : 0U;
    uint8_t cmdFlyB  = flyBOn ? testSpeed : 0U;

    Sluggy_Drive(cmdLeft, cmdRight);
    Sluggy_SetDualShooterPower(cmdFlyA, cmdFlyB);
}

static void CommandServo(uint16_t pulseUs, const char *reason)
{
    // Enforce strict 45-degree clamp [GATE_MIN_SAFE_US..GATE_MAX_SAFE_US]
    if (pulseUs < GATE_MIN_SAFE_US) {
        pulseUs = GATE_MIN_SAFE_US;
    } else if (pulseUs > GATE_MAX_SAFE_US) {
        pulseUs = GATE_MAX_SAFE_US;
    }
    servoPulseUs = pulseUs;
    Sluggy_SetFeederServo(servoPulseUs);
    printf("[%lu ms] MG90S GATE (%s): %u us (Y07 clamped [%u..%u])\r\n",
            (unsigned long)ES_Timer_GetTime(),
            reason,
            (unsigned int)servoPulseUs,
            (unsigned int)GATE_MIN_SAFE_US,
            (unsigned int)GATE_MAX_SAFE_US);
}

static void StopAllActuatorsSafe(void)
{
    leftDir       = 0;
    rightDir      = 0;
    flyAOn        = FALSE;
    flyBOn        = FALSE;
    servoSweeping = FALSE;
    fanOn         = FALSE;
    servoPulseUs  = GATE_HOLD_US;

    // Preserve tuned flywheel balance trim across stops during bench testing
    ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
    Sluggy_StopMotors();
    Sluggy_SetLauncherPower(0);
    Sluggy_SetFeederServo(GATE_HOLD_US);
    Sluggy_SetFan(0);
}

static void PrintMenu(void)
{
    printf("\r\n------------------ INTERACTIVE MOTOR & SENSOR TEST MENU ------------------\r\n");
    printf("  1 / 2 : Left Wheel  (ENB=Y12, IN3=Y09, IN4=Y11) FWD / REV (toggle, sole)\r\n");
    printf("  3 / 4 : Right Wheel (ENA=Z06, IN1=Z03, IN2=Z05) FWD / REV (toggle, sole)\r\n");
    printf("  5 / 6 : Both Wheels FWD / REV (toggle)\r\n");
    printf("  7 / 8 : Tank Spin   CW (L+,R-) / CCW (L-,R+) (toggle)\r\n");
    printf("  9     : Flywheel A Left  (ENA=Y10, 1.8 ohm) ONLY toggle (turns B off)\r\n");
    printf("  0     : Flywheel B Right (ENB=X11, 2.3 ohm) ONLY toggle (turns A off)\r\n");
    printf("  f     : Both Flywheels A + B toggle (with speed-balance trim)\r\n");
    printf("  [ / ] : Flywheel A Left (Y10, 1.8 ohm) trim -%u%% / +%u%% (now L=%u%% vs R=%u%%)\r\n",
            (unsigned int)SHOOTER_TRIM_STEP, (unsigned int)SHOOTER_TRIM_STEP,
            (unsigned int)Sluggy_GetLeftShooterTrim(),
            (unsigned int)Sluggy_GetRightShooterTrim());
    printf("  r     : Reset Flywheel trim to defaults (L=%u%%, R=%u%%)\r\n",
            (unsigned int)SHOOTER_LEFT_SCALE_PCT,
            (unsigned int)SHOOTER_RIGHT_SCALE_PCT);
    printf("  g     : MG90S Gate (Y07) toggle %u <-> %u us (strict 45 deg max)\r\n",
            (unsigned int)GATE_HOLD_US, (unsigned int)GATE_FEED_US);
    printf("  w     : MG90S Gate continuous 45-deg sweep toggle (%u ms)\r\n",
            (unsigned int)SERVO_SWEEP_PERIOD_MS);
    printf("  a / d : MG90S Gate nudge -%u / +%u us (clamped [%u..%u])\r\n",
            (unsigned int)SERVO_NUDGE_US, (unsigned int)SERVO_NUDGE_US,
            (unsigned int)GATE_MIN_SAFE_US, (unsigned int)GATE_MAX_SAFE_US);
    printf("  + / - : Motor/Flywheel speed +10%% / -10%% (%u..%u%%, now %u%%)\r\n",
            (unsigned int)TEST_SPEED_MIN, (unsigned int)TEST_SPEED_MAX,
            (unsigned int)testSpeed);
    printf("  n     : Optional Fan MOSFET (Z11) toggle ON/OFF\r\n");
    printf("  p     : Pause / Resume 1.0 s auto sensor dashboard (now %s)\r\n",
            dashboardAuto ? "AUTO" : "PAUSED");
    printf("  s     : Print one sensor + actuator snapshot immediately\r\n");
    printf("  m / ? : Reprint this menu\r\n");
    printf("  x / SP: EMERGENCY STOP ALL (motors/flywheels/fan OFF, gate %u us)\r\n",
            (unsigned int)GATE_HOLD_US);
    printf("--------------------------------------------------------------------------\r\n");
}

static void SetDriveCommand(int8_t newL, int8_t newR, const char *label)
{
    int8_t cmdLeft;
    int8_t cmdRight;

    if ((leftDir == newL) && (rightDir == newR)) {
        leftDir  = 0;
        rightDir = 0;
        ApplyActuatorOutputs();
        printf("[%lu ms] DRIVE: %s -> STOPPED (L=0%%, R=0%%)\r\n",
                (unsigned long)ES_Timer_GetTime(), label);
    } else {
        leftDir  = newL;
        rightDir = newR;
        ApplyActuatorOutputs();
        cmdLeft  = (int8_t)(leftDir  * (int8_t)testSpeed);
        cmdRight = (int8_t)(rightDir * (int8_t)testSpeed);
        printf("[%lu ms] DRIVE: %s -> L(ENB=Y12)=%+4d%%, R(ENA=Z06)=%+4d%%\r\n",
                (unsigned long)ES_Timer_GetTime(),
                label,
                (int)cmdLeft,
                (int)cmdRight);
    }
}

static void PrintDashboard(void)
{
    // Sensor dashboard silenced. Events still print from RunCumulativeTestService.
    /*
    uint8_t  bumps   = Sluggy_ReadBumpersRaw();
    uint8_t  bcDig   = Sluggy_ReadBeaconDigitalRaw();

    uint16_t bnLAdc  = Sluggy_ReadBannerLeft();
    uint16_t bnRAdc  = Sluggy_ReadBannerRight();
    uint8_t  bnMask  = Sluggy_GetCachedBannerMask();

    uint16_t tFL     = (TAPE_ENABLED_MASK & TAPE_FL_MASK) ? Sluggy_ReadTapeSensor(TAPE_FL_AD_PIN) : 0;
    uint16_t tFC     = (TAPE_ENABLED_MASK & TAPE_FC_MASK) ? Sluggy_ReadTapeSensor(TAPE_FC_AD_PIN) : 0;
    uint16_t tFR     = (TAPE_ENABLED_MASK & TAPE_FR_MASK) ? Sluggy_ReadTapeSensor(TAPE_FR_AD_PIN) : 0;
    uint16_t tRL     = (TAPE_ENABLED_MASK & TAPE_RL_MASK) ? Sluggy_ReadTapeSensor(TAPE_RL_AD_PIN) : 0;
    uint16_t tRC     = (TAPE_ENABLED_MASK & TAPE_RC_MASK) ? Sluggy_ReadTapeSensor(TAPE_RC_AD_PIN) : 0;
    uint16_t tRR     = (TAPE_ENABLED_MASK & TAPE_RR_MASK) ? Sluggy_ReadTapeSensor(TAPE_RR_AD_PIN) : 0;
    uint16_t batAdc  = Sluggy_ReadBatteryRaw();

    int8_t   cmdL    = (int8_t)(leftDir  * (int8_t)testSpeed);
    int8_t   cmdR    = (int8_t)(rightDir * (int8_t)testSpeed);
    uint8_t  cmdFlyA = flyAOn ? testSpeed : 0U;
    uint8_t  cmdFlyB = flyBOn ? testSpeed : 0U;
    uint8_t  trimL   = Sluggy_GetLeftShooterTrim();
    uint8_t  trimR   = Sluggy_GetRightShooterTrim();
    uint8_t  effFlyA = EffectiveFlyPercent(cmdFlyA, trimL);
    uint8_t  effFlyB = EffectiveFlyPercent(cmdFlyB, trimR);

    printf("\r\n========== CUMULATIVE SENSOR & BUMPER MONITOR [%lu ms | Events: %lu] ==========\r\n",
            (unsigned long)ES_Timer_GetTime(),
            (unsigned long)totalEvents);

    printf("4x BUMPERS (X7-10) : FL(X8):%u  FR(X7):%u  RL(X10):%u  RR(X9):%u  (mask=0x%X)\r\n",
            (bumps & BUMP_FL_MASK) ? 1 : 0,
            (bumps & BUMP_FR_MASK) ? 1 : 0,
            (bumps & BUMP_RL_MASK) ? 1 : 0,
            (bumps & BUMP_RR_MASK) ? 1 : 0,
            bumps);

    printf("2kHz BEACON (Z7)   : DIG(Z7)=%s (digital detect only)\r\n",
            bcDig ? "FOUND" : "clear");

    printf("FLOOR TAPE FRONT   : FL(V5)=%4u(%u)  FR(V7)=%4u(%u)",
            tFL, (cachedTapeMask & TAPE_FL_MASK) ? 1 : 0,
            tFR, (cachedTapeMask & TAPE_FR_MASK) ? 1 : 0);
    if (TAPE_ENABLED_MASK & TAPE_FC_MASK) {
        printf("  FC(V6)=%4u(%u)", tFC, (cachedTapeMask & TAPE_FC_MASK) ? 1 : 0);
    }
    printf("\r\n");

    printf("FLOOR TAPE REAR    : RL(W3)=%4u(%u)  RR(W5)=%4u(%u)",
            tRL, (cachedTapeMask & TAPE_RL_MASK) ? 1 : 0,
            tRR, (cachedTapeMask & TAPE_RR_MASK) ? 1 : 0);
    if (TAPE_ENABLED_MASK & TAPE_RC_MASK) {
        printf("  RC(W4)=%4u(%u)", tRC, (cachedTapeMask & TAPE_RC_MASK) ? 1 : 0);
    }
    printf("  (mask=0x%02X)\r\n", cachedTapeMask);

    printf("TOP BANNER (V4/V8) : L(V4)=%4u(%u)  R(V8)=%4u(%u) | mask=0x%X | State=%s\r\n",
            bnLAdc, (bnMask & BANNER_LEFT_MASK) ? 1 : 0,
            bnRAdc, (bnMask & BANNER_RIGHT_MASK) ? 1 : 0,
            bnMask,
            BannerStateStr(cachedBannerSt));

#if HAS_TRACK_WIRE
    {
        uint16_t twAdc = Sluggy_ReadTrackWire();
        uint16_t twMv  = AdcToMillivolts(twAdc);
        printf("TRACK WIRE (V3)    : ADC=%4u (%u.%02uV) | %s\r\n",
                twAdc, twMv / 1000U, (twMv % 1000U) / 10U,
                cachedTrackWire ? "FOUND" : "lost");
    }
#else
    printf("TRACK WIRE (V3)    : DISABLED (HAS_TRACK_WIRE=0; V-4/V-8 Optical Mode)\r\n");
#endif

    printf("BATTERY (BAT_VOLT) : ADC=%4u\r\n", batAdc);
    printf("ACTUATORS (SPD=%u%%): Drive L=%+4d%% R=%+4d%% | Fly A=%u%%(eff%u%%) B=%u%%(eff%u%%) FlyTrim L=%u%% R=%u%% | Gate=%u us%s | Fan=%s\r\n",
            (unsigned int)testSpeed,
            (int)cmdL,
            (int)cmdR,
            (unsigned int)cmdFlyA,
            (unsigned int)effFlyA,
            (unsigned int)cmdFlyB,
            (unsigned int)effFlyB,
            (unsigned int)trimL,
            (unsigned int)trimR,
            (unsigned int)servoPulseUs,
            servoSweeping ? "(SWEEP)" : "",
            fanOn ? "ON" : "OFF");
    printf("MENU KEYS          : 1-8 Drive | 9/0/f Fly | [/]/r Trim | g/w/a/d Gate | +/- Spd | n Fan | p Pause | m Menu | x STOP\r\n");
    printf("================================================================================\r\n");
    */
}

static void HandleMenuKey(char c)
{
    uint8_t cmdA;
    uint8_t cmdB;
    uint8_t trimL;
    uint8_t trimR;

    switch (c) {
    case '1':
        SetDriveCommand(+1, 0, "LEFT WHEEL (ENB=Y12) FWD");
        break;

    case '2':
        SetDriveCommand(-1, 0, "LEFT WHEEL (ENB=Y12) REV");
        break;

    case '3':
        SetDriveCommand(0, +1, "RIGHT WHEEL (ENA=Z06) FWD");
        break;

    case '4':
        SetDriveCommand(0, -1, "RIGHT WHEEL (ENA=Z06) REV");
        break;

    case '5':
        SetDriveCommand(+1, +1, "BOTH WHEELS FWD");
        break;

    case '6':
        SetDriveCommand(-1, -1, "BOTH WHEELS REV");
        break;

    case '7':
        SetDriveCommand(+1, -1, "TANK SPIN CW");
        break;

    case '8':
        SetDriveCommand(-1, +1, "TANK SPIN CCW");
        break;

    case '9':
        if (flyAOn && !flyBOn) {
            flyAOn = FALSE;
        } else {
            flyAOn = TRUE;
            flyBOn = FALSE;
        }
        ApplyActuatorOutputs();
        cmdA  = flyAOn ? testSpeed : 0U;
        trimL = Sluggy_GetLeftShooterTrim();
        printf("[%lu ms] FLYWHEEL A (ENA=Y10 ONLY): cmd %u%% -> eff L=%u%% R=0%% (trim %u%%)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)cmdA,
                (unsigned int)EffectiveFlyPercent(cmdA, trimL),
                (unsigned int)trimL);
        break;

    case '0':
        if (flyBOn && !flyAOn) {
            flyBOn = FALSE;
        } else {
            flyAOn = FALSE;
            flyBOn = TRUE;
        }
        ApplyActuatorOutputs();
        cmdB  = flyBOn ? testSpeed : 0U;
        trimR = Sluggy_GetRightShooterTrim();
        printf("[%lu ms] FLYWHEEL B (ENB=X11 ONLY): cmd %u%% -> eff L=0%% R=%u%% (trim %u%%)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)cmdB,
                (unsigned int)EffectiveFlyPercent(cmdB, trimR),
                (unsigned int)trimR);
        break;

    case 'f':
    case 'F':
        if (flyAOn && flyBOn) {
            flyAOn = FALSE;
            flyBOn = FALSE;
        } else {
            flyAOn = TRUE;
            flyBOn = TRUE;
        }
        ApplyActuatorOutputs();
        cmdA  = flyAOn ? testSpeed : 0U;
        cmdB  = flyBOn ? testSpeed : 0U;
        trimL = Sluggy_GetLeftShooterTrim();
        trimR = Sluggy_GetRightShooterTrim();
        printf("[%lu ms] BOTH FLYWHEELS (A=Y10, B=X11): cmd %u%% -> eff L=%u%% R=%u%% (FlyTrim L=%u%% R=%u%%)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)cmdA,
                (unsigned int)EffectiveFlyPercent(cmdA, trimL),
                (unsigned int)EffectiveFlyPercent(cmdB, trimR),
                (unsigned int)trimL,
                (unsigned int)trimR);
        break;

    case '[':
        trimL = Sluggy_GetLeftShooterTrim();
        trimR = Sluggy_GetRightShooterTrim();
        if (trimL >= (SHOOTER_TRIM_MIN + SHOOTER_TRIM_STEP)) {
            trimL -= SHOOTER_TRIM_STEP;
        } else {
            trimL = SHOOTER_TRIM_MIN;
        }
        Sluggy_SetShooterTrim(trimL, trimR);
        ApplyActuatorOutputs();
        cmdA = flyAOn ? testSpeed : 0U;
        cmdB = flyBOn ? testSpeed : 0U;
        printf("[%lu ms] FLYWHEEL TRIM: L=%u%% R=%u%% | eff FlyA=%u%% FlyB=%u%%\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)Sluggy_GetLeftShooterTrim(),
                (unsigned int)Sluggy_GetRightShooterTrim(),
                (unsigned int)EffectiveFlyPercent(cmdA, Sluggy_GetLeftShooterTrim()),
                (unsigned int)EffectiveFlyPercent(cmdB, Sluggy_GetRightShooterTrim()));
        break;

    case ']':
        trimL = Sluggy_GetLeftShooterTrim();
        trimR = Sluggy_GetRightShooterTrim();
        if ((trimL + SHOOTER_TRIM_STEP) <= SHOOTER_TRIM_MAX) {
            trimL += SHOOTER_TRIM_STEP;
        } else {
            trimL = SHOOTER_TRIM_MAX;
        }
        Sluggy_SetShooterTrim(trimL, trimR);
        ApplyActuatorOutputs();
        cmdA = flyAOn ? testSpeed : 0U;
        cmdB = flyBOn ? testSpeed : 0U;
        printf("[%lu ms] FLYWHEEL TRIM: L=%u%% R=%u%% | eff FlyA=%u%% FlyB=%u%%\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)Sluggy_GetLeftShooterTrim(),
                (unsigned int)Sluggy_GetRightShooterTrim(),
                (unsigned int)EffectiveFlyPercent(cmdA, Sluggy_GetLeftShooterTrim()),
                (unsigned int)EffectiveFlyPercent(cmdB, Sluggy_GetRightShooterTrim()));
        break;

    case 'r':
    case 'R':
        Sluggy_SetShooterTrim(SHOOTER_LEFT_SCALE_PCT, SHOOTER_RIGHT_SCALE_PCT);
        ApplyActuatorOutputs();
        cmdA = flyAOn ? testSpeed : 0U;
        cmdB = flyBOn ? testSpeed : 0U;
        printf("[%lu ms] FLYWHEEL TRIM RESET -> L=%u%% R=%u%% | eff FlyA=%u%% FlyB=%u%%\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)Sluggy_GetLeftShooterTrim(),
                (unsigned int)Sluggy_GetRightShooterTrim(),
                (unsigned int)EffectiveFlyPercent(cmdA, Sluggy_GetLeftShooterTrim()),
                (unsigned int)EffectiveFlyPercent(cmdB, Sluggy_GetRightShooterTrim()));
        break;

    case 'g':
    case 'G': {
        uint16_t nextPulse;
        servoSweeping = FALSE;
        ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
        nextPulse = (servoPulseUs < ((GATE_HOLD_US + GATE_FEED_US) / 2U))
                    ? GATE_FEED_US : GATE_HOLD_US;
        CommandServo(nextPulse, "toggle 'g' 45-deg");
        break;
    }

    case 'w':
    case 'W':
        if (!servoSweeping) {
            servoSweeping = TRUE;
            printf("[%lu ms] MG90S SWEEP: START (%u <-> %u us every %u ms)\r\n",
                    (unsigned long)ES_Timer_GetTime(),
                    (unsigned int)GATE_HOLD_US,
                    (unsigned int)GATE_FEED_US,
                    (unsigned int)SERVO_SWEEP_PERIOD_MS);
            CommandServo(GATE_FEED_US, "sweep");
            ES_Timer_InitTimer(SERVO_SWEEP_TIMER, SERVO_SWEEP_PERIOD_MS);
        } else {
            servoSweeping = FALSE;
            ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
            CommandServo(GATE_HOLD_US, "sweep stop");
        }
        break;

    case 'a':
    case 'A':
        servoSweeping = FALSE;
        ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
        CommandServo((servoPulseUs > (GATE_MIN_SAFE_US + SERVO_NUDGE_US))
                     ? (servoPulseUs - SERVO_NUDGE_US) : GATE_MIN_SAFE_US,
                     "nudge 'a'");
        break;

    case 'd':
    case 'D':
        servoSweeping = FALSE;
        ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
        CommandServo((servoPulseUs < (GATE_MAX_SAFE_US - SERVO_NUDGE_US))
                     ? (servoPulseUs + SERVO_NUDGE_US) : GATE_MAX_SAFE_US,
                     "nudge 'd'");
        break;

    case '+':
    case '=':
        if (testSpeed + TEST_SPEED_STEP <= TEST_SPEED_MAX) {
            testSpeed += TEST_SPEED_STEP;
        } else {
            testSpeed = TEST_SPEED_MAX;
        }
        ApplyActuatorOutputs();
        printf("[%lu ms] TEST SPEED -> %u%% (applied to active Drive/Flywheels)\r\n",
                (unsigned long)ES_Timer_GetTime(), (unsigned int)testSpeed);
        break;

    case '-':
    case '_':
        if (testSpeed >= (TEST_SPEED_MIN + TEST_SPEED_STEP)) {
            testSpeed -= TEST_SPEED_STEP;
        } else {
            testSpeed = TEST_SPEED_MIN;
        }
        ApplyActuatorOutputs();
        printf("[%lu ms] TEST SPEED -> %u%% (applied to active Drive/Flywheels)\r\n",
                (unsigned long)ES_Timer_GetTime(), (unsigned int)testSpeed);
        break;

    case 'n':
    case 'N':
        fanOn = !fanOn;
        Sluggy_SetFan(fanOn);
        printf("[%lu ms] FAN MOSFET (Z11): %s\r\n",
                (unsigned long)ES_Timer_GetTime(),
                fanOn ? "ON" : "OFF");
        break;

    case 'p':
    case 'P':
        dashboardAuto = !dashboardAuto;
        if (dashboardAuto) {
            ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);
        } else {
            ES_Timer_StopTimer(TEST_DASHBOARD_TIMER);
        }
        printf("[%lu ms] AUTO 1.0s DASHBOARD: %s (press 's' for snapshot)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                dashboardAuto ? "RESUMED" : "PAUSED");
        break;

    case 's':
    case 'S':
        PrintDashboard();
        break;

    case 'm':
    case 'M':
    case '?':
        PrintMenu();
        break;

    case 'x':
    case 'X':
    case ' ':
        StopAllActuatorsSafe();
        printf("[%lu ms] >>> EMERGENCY STOP: All motors/flywheels/fan OFF, gate closed (%u us)\r\n",
                (unsigned long)ES_Timer_GetTime(), (unsigned int)GATE_HOLD_US);
        break;

    default:
        break;
    }
}

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

uint8_t InitCumulativeTestService(uint8_t Priority)
{
    ES_Event ThisEvent;
    MyPriority = Priority;

    // Guarantee all actuators start safely idle
    StopAllActuatorsSafe();

    totalEvents     = 0;
    cachedBumpMask  = Sluggy_ReadBumpersRaw();
    cachedTapeMask  = Sluggy_GetCachedTapeMask();
    cachedBeacon    = Sluggy_ReadBeaconDigitalRaw();
    cachedBannerSt  = 0;
    cachedTrackWire = 0;
    dashboardAuto   = TRUE;
    RefreshLEDs();

    printf("\r\n*** SLUGGY POTTER CUMULATIVE SENSOR + MOTOR TEST MENU (NOV 24 MAP) ***\r\n");
    printf("Pull JP7 Bank 2 Jumper! Motors/Flywheels/Gate start IDLE SAFE.\r\n");
    printf("  Bumpers  : FR=X07, FL=X08, RR=X09, RL=X10 (10k pull-ups to 3.3V)\r\n");
    printf("  Beacon   : Z07 (digital detect only)\r\n");
    printf("  Floor    : FL=V05, FR=V07, RL=W03, RR=W05 (enabled=0x%02X)\r\n", TAPE_ENABLED_MASK);
    printf("  Top Ban. : L=V04, R=V08 | TrackWire(V03): %s\r\n", HAS_TRACK_WIRE ? "ENABLED" : "OFF");
    printf("  Drive L  : ENB=Y12 (IN3=Y09, IN4=Y11) | Drive R: ENA=Z06 (IN1=Z03, IN2=Z05)\r\n");
    printf("  Flywheels: A=Y10(1.8ohm trim=%u%%), B=X11(2.3ohm trim=%u%%) | Gate: Y07 [%u..%u us]\r\n",
            (unsigned int)Sluggy_GetLeftShooterTrim(),
            (unsigned int)Sluggy_GetRightShooterTrim(),
            (unsigned int)GATE_MIN_SAFE_US,
            (unsigned int)GATE_MAX_SAFE_US);
    PrintMenu();

    ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);
    ES_Timer_InitTimer(MOTOR_KEY_TIMER, KEY_POLL_PERIOD_MS);

    ThisEvent.EventType = ES_INIT;
    if (ES_PostToService(MyPriority, ThisEvent) == TRUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

uint8_t PostCumulativeTestService(ES_Event ThisEvent)
{
    return ES_PostToService(MyPriority, ThisEvent);
}

ES_Event RunCumulativeTestService(ES_Event ThisEvent)
{
    ES_Event ReturnEvent;
    ReturnEvent.EventType = ES_NO_EVENT;

    switch (ThisEvent.EventType) {
    case ES_INIT:
        ES_Timer_InitTimer(MOTOR_KEY_TIMER, KEY_POLL_PERIOD_MS);
        ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);
        break;

    case ES_TIMEOUT:
        if (ThisEvent.EventParam == TEST_DASHBOARD_TIMER) {
            if (dashboardAuto) {
                PrintDashboard();
                ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);
            }
        } else if (ThisEvent.EventParam == MOTOR_KEY_TIMER) {
            while (!IsReceiveEmpty()) {
                HandleMenuKey(GetChar());
            }
            ES_Timer_InitTimer(MOTOR_KEY_TIMER, KEY_POLL_PERIOD_MS);
        } else if (ThisEvent.EventParam == SERVO_SWEEP_TIMER) {
            if (servoSweeping) {
                uint16_t nextPulse = (servoPulseUs < ((GATE_HOLD_US + GATE_FEED_US) / 2U))
                                     ? GATE_FEED_US : GATE_HOLD_US;
                CommandServo(nextPulse, "sweep");
                ES_Timer_InitTimer(SERVO_SWEEP_TIMER, SERVO_SWEEP_PERIOD_MS);
            }
        }
        break;

    case BUMP_PRESSED:
    case BUMP_RELEASED:
        totalEvents++;
        cachedBumpMask = (uint8_t)ThisEvent.EventParam;
        RefreshLEDs();
        printf("[%lu ms] EVENT: %-16s | mask=0x%X [FL:%u FR:%u RL:%u RR:%u]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                cachedBumpMask,
                (cachedBumpMask & BUMP_FL_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_FR_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_RL_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_RR_MASK) ? 1 : 0);
        break;

    case BEACON_FOUND:
    case BEACON_LOST:
        totalEvents++;
        cachedBeacon = (ThisEvent.EventType == BEACON_FOUND) ? 1 : 0;
        printf("[%lu ms] EVENT: %-16s | Z7 Digital=%u\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                (unsigned int)ThisEvent.EventParam);
        break;

    case TAPE_DETECTED:
    case TAPE_CLEARED:
        totalEvents++;
        cachedTapeMask = (uint8_t)ThisEvent.EventParam;
        RefreshLEDs();
        printf("[%lu ms] EVENT: %-16s | mask=0x%02X [FL:%u FR:%u RL:%u RR:%u]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                cachedTapeMask,
                (cachedTapeMask & TAPE_FL_MASK) ? 1 : 0,
                (cachedTapeMask & TAPE_FR_MASK) ? 1 : 0,
                (cachedTapeMask & TAPE_RL_MASK) ? 1 : 0,
                (cachedTapeMask & TAPE_RR_MASK) ? 1 : 0);
        break;

    case TOWER_BODY_SEEN:
        totalEvents++;
        cachedBannerSt = 1;
        printf("[%lu ms] EVENT: %-16s | Min Banner ADC=%u (%u mV) [Reflective Tower]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam));
        break;

    case TOWER_BODY_LOST:
        totalEvents++;
        cachedBannerSt = 0;
        printf("[%lu ms] EVENT: %-16s | Banner ADC=%u (%u mV)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam));
        break;

    case BANNER_FOUND:
        totalEvents++;
        cachedBannerSt = 2;
        printf("[%lu ms] EVENT: %-16s | mask=0x%X [L(V4):%u R(V8):%u]%s\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                (unsigned int)ThisEvent.EventParam,
                (ThisEvent.EventParam & BANNER_LEFT_MASK) ? 1 : 0,
                (ThisEvent.EventParam & BANNER_RIGHT_MASK) ? 1 : 0,
                (ThisEvent.EventParam == BANNER_BOTH_MASK) ? " [CENTERED!]" : "");
        break;

    case BANNER_LOST:
        totalEvents++;
        cachedBannerSt = 1;
        printf("[%lu ms] EVENT: %-16s | mask=0x%X [Back on Bright Body]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                (unsigned int)ThisEvent.EventParam);
        break;

    case TRACK_WIRE_FOUND:
    case TRACK_WIRE_LOST:
        totalEvents++;
        cachedTrackWire = (ThisEvent.EventType == TRACK_WIRE_FOUND) ? 1 : 0;
        printf("[%lu ms] EVENT: %-16s | V3 ADC=%u (%u mV)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                ThisEvent.EventParam,
                AdcToMillivolts(ThisEvent.EventParam));
        break;

    default:
        break;
    }

    return ReturnEvent;
}
