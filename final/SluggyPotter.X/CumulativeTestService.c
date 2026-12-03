/****************************************************************************
 * File:   CumulativeTestService.c
 * Description:
 *   Cumulative bench-test service for ALL Sluggy Potter sensors & bumpers
 *   PLUS an interactive 115200-baud serial menu to test each drive wheel,
 *   each flywheel (with live Left/Right speed-balance trim), the MG90S gate
 *   servo (including a dedicated 'v' Start-Angle & Stroke Calibration
 *   Sub-Menu), and optional fan:
 *     - Monitors Bumpers (FR=X06, FL=X08, RR=X05, RL=X10), Digital Beacon
 *       (Z-07), Floor Tape (V-5/V-7/W-3/W-5), Dual Top Banner (V-4/V-8),
 *       Optional Track Wire (V-3), and Battery Voltage.
 *     - Logs every incoming sensor/bumper event immediately with timestamp.
 *     - Keeps the 1.0 s dashboard off at boot so serial menus stay clean
 *       ('s' prints a snapshot anytime; 'p' toggles auto 1.0 s dashboard).
 *     - Polls UART every 50 ms (MOTOR_KEY_TIMER) for single-key actuator tests.
 *     - Writes LEDs ONLY via Sluggy_SetLEDs() (LED_BANK1 Red only; never
 *       touches Bank 2 or Bank 3 pins used by bumpers).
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
#define SERVO_SHOT_DELAY_MS     1000    /* 1.0 s delay per shot between open pulses */
#define SERVO_OPEN_DWELL_MS     300     /* Dwell after forward push completes (~120 ms mech + dwell) */
#define SERVO_SPEED_MIN_STEP    1       /* Slowest bench step: 1 us / 10 ms (~6.0 s stroke) */
#define SERVO_SPEED_MAX_STEP    50      /* Fastest bench step: 50 us / 10 ms (~120 ms stroke) */
#define SERVO_FINE_STEP_US      10      /* Fine ~1 deg calibration step */
#define SERVO_COARSE_STEP_US    50      /* Coarse ~5 deg calibration step */
#define SERVO_NUDGE_US          SERVO_COARSE_STEP_US
#define GATE_DEFAULT_DELTA_US   ((int16_t)((int32_t)GATE_FEED_US - (int32_t)GATE_HOLD_US))

#define SERVO_MODE_IDLE         0
#define SERVO_MODE_SWEEP        1
#define SERVO_MODE_ONE_SHOT     2

#define TEST_SPEED_DEFAULT      30      /* Default motor/flywheel test speed (%) */
#define TEST_SPEED_MIN          20      /* Minimum test speed (%) */
#define TEST_SPEED_MAX          100     /* Maximum test speed (%) */
#define TEST_SPEED_STEP         10      /* '+' / '-' speed increment (%) */

#define SHOOTER_TRIM_MIN        40      /* Minimum flywheel balance scale (%) */
#define SHOOTER_TRIM_MAX        100     /* Maximum flywheel balance scale (%) */
#define SHOOTER_TRIM_STEP       2       /* '[' / ']' flywheel balance step (%) */

/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 **********************************************/
static uint8_t  MyPriority;
static uint32_t totalEvents = 0;

static uint8_t cachedBumpMask  = 0;
static uint8_t cachedTapeMask  = 0;
static uint8_t cachedBeacon    = 0;
static uint8_t cachedBannerSt  = 0;     /* 0 = AIR/IDLE, 1 = TOWER_BRIGHT, 2 = BANNER_DARK */
static uint8_t cachedTrackWire = 0;

/* Interactive actuator test state (all initialized safely idle) */
static int8_t   leftDir         = 0;                  /* -1 = REV, 0 = STOP, +1 = FWD */
static int8_t   rightDir        = 0;                  /* -1 = REV, 0 = STOP, +1 = FWD */
static uint8_t  flyAOn          = FALSE;              /* Flywheel A (Left, ENA=Y10, 1.8 ohm) */
static uint8_t  flyBOn          = FALSE;              /* Flywheel B (Right, ENB=X11, 2.3 ohm) */
static uint8_t  testSpeed       = TEST_SPEED_DEFAULT;
static uint8_t  inServoMenu     = FALSE;
static uint8_t  servoMotionMode = SERVO_MODE_IDLE;
static uint16_t servoStartUs    = GATE_HOLD_US;       /* Calibrated START (closed) pulse */
static int16_t  servoDeltaUs    = GATE_DEFAULT_DELTA_US; /* Signed MOVE stroke (us) */
static uint16_t servoPulseUs    = GATE_HOLD_US;       /* Live commanded servo pulse */
static uint8_t  fanOn           = FALSE;
static uint8_t  dashboardAuto   = FALSE;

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

static uint16_t ClampPulseUs(int32_t us)
{
    if (us < (int32_t)MINPULSE) {
        return (uint16_t)MINPULSE;
    }
    if (us > (int32_t)MAXPULSE) {
        return (uint16_t)MAXPULSE;
    }
    return (uint16_t)us;
}

static uint16_t GetServoOpenUs(void)
{
    return ClampPulseUs((int32_t)servoStartUs + (int32_t)servoDeltaUs);
}

static void ClampServoDeltaForStart(void)
{
    int32_t minDelta = (int32_t)MINPULSE - (int32_t)servoStartUs;
    int32_t maxDelta = (int32_t)MAXPULSE - (int32_t)servoStartUs;
    if ((int32_t)servoDeltaUs < minDelta) {
        servoDeltaUs = (int16_t)minDelta;
    } else if ((int32_t)servoDeltaUs > maxDelta) {
        servoDeltaUs = (int16_t)maxDelta;
    }
}

static uint16_t UsToApproxDeg(uint16_t us)
{
    if (us <= (uint16_t)MINPULSE) {
        return 0U;
    }
    return (uint16_t)(((uint32_t)(us - (uint16_t)MINPULSE) + 5U) / 10U);
}

static int16_t DeltaUsToApproxDeg(int16_t deltaUs)
{
    if (deltaUs >= 0) {
        return (int16_t)(((int32_t)deltaUs + 5) / 10);
    }
    return -(int16_t)(((-(int32_t)deltaUs) + 5) / 10);
}

static void RefreshLEDs(void)
{
    // Sluggy_SetLEDs ignores non-BANK1 banks to keep X-05/06/08/10 bumper pins inputs
    Sluggy_SetLEDs(LED_BANK1, cachedBumpMask & 0x0F);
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

static void StopServoMotion(void)
{
    servoMotionMode = SERVO_MODE_IDLE;
    ES_Timer_StopTimer(SERVO_SWEEP_TIMER);
}

static uint16_t ComputeStepForMove(uint16_t fromUs, uint16_t toUs)
{
    return (toUs < fromUs) ? Sluggy_GetFeederOpenStep() : Sluggy_GetFeederCloseStep();
}

static uint16_t ComputeRampMs(uint16_t fromUs, uint16_t toUs, uint16_t stepUsPer10ms)
{
    uint16_t absDiff = (fromUs >= toUs) ? (uint16_t)(fromUs - toUs)
                                        : (uint16_t)(toUs - fromUs);
    uint16_t step    = (stepUsPer10ms > 0U) ? stepUsPer10ms : 1U;
    uint32_t ticks   = ((uint32_t)absDiff + (uint32_t)step - 1U) / (uint32_t)step;
    return (uint16_t)(ticks * 10U);
}

static void CommandServoCal(uint16_t pulseUs, const char *reason)
{
    uint16_t openUs    = GetServoOpenUs();
    uint16_t openStep  = Sluggy_GetFeederOpenStep();
    uint16_t closeStep = Sluggy_GetFeederCloseStep();
    uint16_t backMs    = ComputeRampMs(openUs, servoStartUs, ComputeStepForMove(openUs, servoStartUs));

    servoPulseUs = ClampPulseUs((int32_t)pulseUs);
    Sluggy_SetFeederServoTargetRaw(servoPulseUs);
    printf("[%lu ms] SERVO (%s): tgt=%u us (~%u deg) | START=%u OPEN=%u MOVE=%+d | spd O=%u C=%u us/10ms (back ~%u ms)\r\n",
            (unsigned long)ES_Timer_GetTime(),
            reason,
            (unsigned int)servoPulseUs,
            (unsigned int)UsToApproxDeg(servoPulseUs),
            (unsigned int)servoStartUs,
            (unsigned int)openUs,
            (int)servoDeltaUs,
            (unsigned int)openStep,
            (unsigned int)closeStep,
            (unsigned int)backMs);
}

static void StopAllActuatorsSafe(void)
{
    leftDir      = 0;
    rightDir     = 0;
    flyAOn       = FALSE;
    flyBOn       = FALSE;
    fanOn        = FALSE;
    servoPulseUs = servoStartUs;

    // Preserve tuned flywheel balance trim & calibrated servo START/MOVE across stops
    StopServoMotion();
    Sluggy_StopMotors();
    Sluggy_SetLauncherPower(0);
    Sluggy_SetFeederServoTargetRaw(servoStartUs);
    Sluggy_SetFan(0);
}

static void AdjustServoBackSpeed(int8_t delta)
{
    uint16_t openUs    = GetServoOpenUs();
    int32_t  nextClose = (int32_t)Sluggy_GetFeederCloseStep() + (int32_t)delta;

    if (nextClose < (int32_t)SERVO_SPEED_MIN_STEP) {
        nextClose = (int32_t)SERVO_SPEED_MIN_STEP;
    } else if (nextClose > (int32_t)SERVO_SPEED_MAX_STEP) {
        nextClose = (int32_t)SERVO_SPEED_MAX_STEP;
    }

    Sluggy_SetFeederServoSpeeds(Sluggy_GetFeederOpenStep(), (uint16_t)nextClose);
    printf("[%lu ms] SERVO BACKSTROKE SPEED: %u us/10ms (~%u ms for %u -> %u us)\r\n",
            (unsigned long)ES_Timer_GetTime(),
            (unsigned int)nextClose,
            (unsigned int)ComputeRampMs(openUs, servoStartUs, (uint16_t)nextClose),
            (unsigned int)openUs,
            (unsigned int)servoStartUs);
}

static void AdjustServoOpenSpeed(int8_t dir)
{
    static const uint16_t kOpenSpeedPresets[] = {
        10U, 20U, 40U, 60U, 100U, 150U, 200U, 1000U
    };
    const uint8_t numPresets = (uint8_t)(sizeof(kOpenSpeedPresets) / sizeof(kOpenSpeedPresets[0]));
    uint16_t curOpen  = Sluggy_GetFeederOpenStep();
    uint16_t openUs   = GetServoOpenUs();
    uint8_t  idx      = 0U;
    uint8_t  i;

    for (i = 0U; i < numPresets; i++) {
        if (curOpen >= kOpenSpeedPresets[i]) {
            idx = i;
        }
    }

    if ((dir < 0) && (idx > 0U)) {
        idx--;
    } else if ((dir > 0) && ((uint8_t)(idx + 1U) < numPresets)) {
        idx++;
    }

    {
        uint16_t nextOpen = kOpenSpeedPresets[idx];
        uint16_t rampMs   = ComputeRampMs(servoStartUs, openUs, nextOpen);
        Sluggy_SetFeederServoSpeeds(nextOpen, Sluggy_GetFeederCloseStep());
        printf("[%lu ms] SERVO FORWARD PUSH SPEED: %u us/10ms%s (~%u ms ramp for %u -> %u us)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)nextOpen,
                (nextOpen >= 1000U) ? " (FULL)" : "",
                (unsigned int)rampMs,
                (unsigned int)servoStartUs,
                (unsigned int)openUs);
    }
}

static void ToggleServoAutoShots(void)
{
    if (servoMotionMode != SERVO_MODE_SWEEP) {
        uint16_t curUs      = Sluggy_GetFeederServoCurrentUs();
        uint16_t openUs     = GetServoOpenUs();
        uint16_t openWaitMs = (uint16_t)(ComputeRampMs(curUs, openUs, ComputeStepForMove(curUs, openUs))
                                         + SERVO_OPEN_DWELL_MS);
        servoMotionMode = SERVO_MODE_SWEEP;
        printf("[%lu ms] MG90S AUTO SHOTS: START (OPEN %u us, wait ~%u ms -> START %u us + %u ms delay/shot, back=%u us/10ms)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)openUs,
                (unsigned int)openWaitMs,
                (unsigned int)servoStartUs,
                (unsigned int)SERVO_SHOT_DELAY_MS,
                (unsigned int)Sluggy_GetFeederCloseStep());
        CommandServoCal(openUs, "auto shot OPEN");
        ES_Timer_InitTimer(SERVO_SWEEP_TIMER, openWaitMs);
    } else {
        StopServoMotion();
        CommandServoCal(servoStartUs, "auto shots stop");
    }
}

static void PrintServoCalibrationSummary(void)
{
    uint16_t openUs    = GetServoOpenUs();
    uint16_t openStep  = Sluggy_GetFeederOpenStep();
    uint16_t closeStep = Sluggy_GetFeederCloseStep();
    uint16_t openMs    = ComputeRampMs(servoStartUs, openUs, ComputeStepForMove(servoStartUs, openUs));
    uint16_t closeMs   = ComputeRampMs(openUs, servoStartUs, ComputeStepForMove(openUs, servoStartUs));
    int32_t  delta     = (int32_t)openUs - (int32_t)servoStartUs;
    uint16_t absDelta  = (delta >= 0) ? (uint16_t)delta : (uint16_t)(-delta);

    printf("\r\n================== SERVO CALIBRATION VALUES (Y-07) ==================\r\n");
    printf("  START (Closed) : %u us (~%u deg)\r\n",
            (unsigned int)servoStartUs, (unsigned int)UsToApproxDeg(servoStartUs));
    printf("  OPEN  (Feed)   : %u us (~%u deg)\r\n",
            (unsigned int)openUs, (unsigned int)UsToApproxDeg(openUs));
    printf("  MOVE  (Stroke) : %+d us (~%+d deg, abs=%u us)\r\n",
            (int)delta, (int)DeltaUsToApproxDeg((int16_t)delta),
            (unsigned int)absDelta);
    printf("  SPEED (Open)   : %u us/10ms (~%u ms ramp)\r\n",
            (unsigned int)openStep, (unsigned int)openMs);
    printf("  SPEED (Back)   : %u us/10ms (~%u ms ramp)\r\n",
            (unsigned int)closeStep, (unsigned int)closeMs);
    if (absDelta > (uint16_t)GATE_MAX_DELTA_US) {
        printf("  WARNING: Stroke (%u us) > GATE_MAX_DELTA_US (%u us)! Verify no chute stall.\r\n",
                (unsigned int)absDelta, (unsigned int)GATE_MAX_DELTA_US);
    }
    printf("\r\n  Copy-paste into SluggyHardware.h:\r\n");
    printf("    #define GATE_HOLD_US        %u\r\n", (unsigned int)servoStartUs);
    printf("    #define GATE_MAX_DELTA_US   %u\r\n", (unsigned int)absDelta);
    if (delta >= 0) {
        printf("    #define GATE_FEED_US        (GATE_HOLD_US + GATE_MAX_DELTA_US)  /* %u us */\r\n",
                (unsigned int)openUs);
        printf("    #define GATE_MIN_SAFE_US    GATE_HOLD_US\r\n");
        printf("    #define GATE_MAX_SAFE_US    GATE_FEED_US\r\n");
    } else {
        printf("    #define GATE_FEED_US        (GATE_HOLD_US - GATE_MAX_DELTA_US)  /* %u us */\r\n",
                (unsigned int)openUs);
        printf("    #define GATE_MIN_SAFE_US    GATE_FEED_US\r\n");
        printf("    #define GATE_MAX_SAFE_US    GATE_HOLD_US\r\n");
    }
    printf("    #define GATE_OPEN_STEP_US_10MS  %u\r\n", (unsigned int)openStep);
    printf("    #define GATE_CLOSE_STEP_US_10MS %u\r\n", (unsigned int)closeStep);
    printf("=====================================================================\r\n");
}

static void PrintServoMenu(void)
{
    uint16_t openUs      = GetServoOpenUs();
    uint16_t openStep    = Sluggy_GetFeederOpenStep();
    uint16_t closeStep   = Sluggy_GetFeederCloseStep();
    uint16_t openWaitMs  = (uint16_t)(ComputeRampMs(servoStartUs, openUs,
                                                    ComputeStepForMove(servoStartUs, openUs))
                                      + SERVO_OPEN_DWELL_MS);
    uint16_t closeRampMs = ComputeRampMs(openUs, servoStartUs,
                                         ComputeStepForMove(openUs, servoStartUs));
    printf("\r\n============== MG90S SERVO CALIBRATION MENU (Y-07, 1000..2000 us) ==============\r\n");
    printf("  LIVE: TGT=%u us (~%u deg) | START=%u us (~%u deg) | OPEN=%u us | MOVE=%+d us (~%+d deg)\r\n",
            (unsigned int)servoPulseUs, (unsigned int)UsToApproxDeg(servoPulseUs),
            (unsigned int)servoStartUs, (unsigned int)UsToApproxDeg(servoStartUs),
            (unsigned int)openUs,
            (int)servoDeltaUs, (int)DeltaUsToApproxDeg(servoDeltaUs));
    printf("  RAMP: OPEN=%u us/10ms (~%u ms w/dwell) | BACKSTROKE=%u us/10ms (~%u ms)\r\n",
            (unsigned int)openStep, (unsigned int)openWaitMs,
            (unsigned int)closeStep, (unsigned int)closeRampMs);
    printf("--------------------------------------------------------------------------------\r\n");
    printf("  a / d : Fine nudge   -%u / +%u us (~1 deg)  inside [%u..%u us]\r\n",
            (unsigned int)SERVO_FINE_STEP_US, (unsigned int)SERVO_FINE_STEP_US,
            (unsigned int)MINPULSE, (unsigned int)MAXPULSE);
    printf("  j / l : Coarse nudge -%u / +%u us (~5 deg)  inside [%u..%u us]\r\n",
            (unsigned int)SERVO_COARSE_STEP_US, (unsigned int)SERVO_COARSE_STEP_US,
            (unsigned int)MINPULSE, (unsigned int)MAXPULSE);
    printf("  h     : Set START (Closed/Hold) = current POS (%u us)\r\n",
            (unsigned int)servoPulseUs);
    printf("  e     : Set OPEN  (End/Feed)    = current POS (%u us, updates MOVE)\r\n",
            (unsigned int)servoPulseUs);
    printf("  - / + : Adjust MOVE amount -%u / +%u us (~1 deg)\r\n",
            (unsigned int)SERVO_FINE_STEP_US, (unsigned int)SERVO_FINE_STEP_US);
    printf("  [ / ] : Adjust MOVE amount -%u / +%u us (~5 deg)\r\n",
            (unsigned int)SERVO_COARSE_STEP_US, (unsigned int)SERVO_COARSE_STEP_US);
    printf("  i     : Invert MOVE direction (now %s)\r\n",
            (servoDeltaUs >= 0) ? "+ (increasing us)" : "- (decreasing us)");
    printf("  0     : Move servo to START (%u us) now\r\n", (unsigned int)servoStartUs);
    printf("  g     : Toggle servo between START (%u us) <-> OPEN (%u us)\r\n",
            (unsigned int)servoStartUs, (unsigned int)openUs);
    printf("  t     : Test 1-ball shot (OPEN %u us ~%u ms -> slow return %u us ~%u ms)\r\n",
            (unsigned int)openUs, (unsigned int)openWaitMs,
            (unsigned int)servoStartUs, (unsigned int)closeRampMs);
    printf("  w     : Auto shots (OPEN ~%u ms -> return ~%u ms + %u ms delay/shot)\r\n",
            (unsigned int)openWaitMs, (unsigned int)closeRampMs,
            (unsigned int)SERVO_SHOT_DELAY_MS);
    printf("  1 / 2 : Forward push speed slower / faster (now %u, 1000=FULL)\r\n",
            (unsigned int)openStep);
    printf("  , / . : Backstroke speed -1 / +1 us/10ms (now %u, range %u..%u)\r\n",
            (unsigned int)closeStep,
            (unsigned int)SERVO_SPEED_MIN_STEP, (unsigned int)SERVO_SPEED_MAX_STEP);
    printf("  f     : Toggle Both Flywheels ON/OFF (%u%%) for live feed test\r\n",
            (unsigned int)testSpeed);
    printf("  c     : Print copy-paste #defines for SluggyHardware.h\r\n");
    printf("  r     : Reset defaults (START=%u, MOVE=%+d, O=%u, C=%u) & goto START\r\n",
            (unsigned int)GATE_HOLD_US, (int)GATE_DEFAULT_DELTA_US,
            (unsigned int)GATE_OPEN_STEP_US_10MS, (unsigned int)GATE_CLOSE_STEP_US_10MS);
    printf("  m / ? : Reprint this Servo Menu\r\n");
    printf("  x / SP: EMERGENCY STOP ALL -> return servo to START (%u us)\r\n",
            (unsigned int)servoStartUs);
    printf("  q     : Back to Main Motor & Sensor Test Menu\r\n");
    printf("================================================================================\r\n");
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
    printf("  v     : Open SERVO Start-Angle & Move Calibration Sub-Menu (Y07)\r\n");
    printf("  g     : MG90S Gate (Y07) toggle START(%u) <-> OPEN(%u us)\r\n",
            (unsigned int)servoStartUs, (unsigned int)GetServoOpenUs());
    printf("  w     : MG90S Gate auto shots (OPEN ~%u ms -> back ~%u ms + %u ms delay)\r\n",
            (unsigned int)(ComputeRampMs(servoStartUs, GetServoOpenUs(),
                                         ComputeStepForMove(servoStartUs, GetServoOpenUs()))
                           + SERVO_OPEN_DWELL_MS),
            (unsigned int)ComputeRampMs(GetServoOpenUs(), servoStartUs,
                                        ComputeStepForMove(GetServoOpenUs(), servoStartUs)),
            (unsigned int)SERVO_SHOT_DELAY_MS);
    printf("  a / d : MG90S Gate nudge -%u / +%u us\r\n",
            (unsigned int)SERVO_NUDGE_US, (unsigned int)SERVO_NUDGE_US);
    printf("  + / - : Motor/Flywheel speed +10%% / -10%% (%u..%u%%, now %u%%)\r\n",
            (unsigned int)TEST_SPEED_MIN, (unsigned int)TEST_SPEED_MAX,
            (unsigned int)testSpeed);
    printf("  n     : Optional Fan MOSFET (Z11) toggle ON/OFF\r\n");
    printf("  p     : Pause / Resume 1.0 s auto sensor dashboard (now %s)\r\n",
            dashboardAuto ? "AUTO" : "PAUSED");
    printf("  s     : Print one sensor + actuator snapshot immediately\r\n");
    printf("  m / ? : Reprint this menu\r\n");
    printf("  x / SP: EMERGENCY STOP ALL (motors/flywheels/fan OFF, gate %u us)\r\n",
            (unsigned int)servoStartUs);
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

static void AdjustServoMoveDelta(int16_t stepUs, const char *reason)
{
    uint16_t prevOpenUs = GetServoOpenUs();
    int32_t  nextDelta  = (int32_t)servoDeltaUs + (int32_t)stepUs;

    StopServoMotion();
    servoDeltaUs = (int16_t)nextDelta;
    ClampServoDeltaForStart();

    if (servoPulseUs == prevOpenUs) {
        // Live-track OPEN angle by the exact step when currently holding OPEN
        CommandServoCal(GetServoOpenUs(), reason);
    } else {
        printf("[%lu ms] SERVO (%s): MOVE=%+d us (~%+d deg) -> START=%u OPEN=%u (press 'g'/'t' to test)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                reason,
                (int)servoDeltaUs,
                (int)DeltaUsToApproxDeg(servoDeltaUs),
                (unsigned int)servoStartUs,
                (unsigned int)GetServoOpenUs());
    }
}

static void PrintDashboard(void)
{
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

    printf("4x BUMPERS (X-PORT): FR(X6):%u  FL(X8):%u  RR(X5):%u  RL(X10):%u  (mask=0x%X)\r\n",
            (bumps & BUMP_FR_MASK) ? 1 : 0,
            (bumps & BUMP_FL_MASK) ? 1 : 0,
            (bumps & BUMP_RR_MASK) ? 1 : 0,
            (bumps & BUMP_RL_MASK) ? 1 : 0,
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
    printf("ACTUATORS (SPD=%u%%): Drive L=%+4d%% R=%+4d%% | Fly A=%u%%(eff%u%%) B=%u%%(eff%u%%) Trim=%u/%u%% | Gate=%u us [S=%u M=%+d]%s | Fan=%s\r\n",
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
            (unsigned int)servoStartUs,
            (int)servoDeltaUs,
            (servoMotionMode == SERVO_MODE_SWEEP) ? "(SWEEP)" : "",
            fanOn ? "ON" : "OFF");
    printf("MENU KEYS          : 1-8 Drive | 9/0/f Fly | [/]/r Trim | v ServoMenu | g/w/a/d Gate | +/- Spd | p Auto | m Menu | x STOP\r\n");
    printf("================================================================================\r\n");
}

static void HandleServoMenuKey(char c)
{
    uint16_t openUs;
    uint8_t  cmdA;
    uint8_t  cmdB;
    uint8_t  trimL;
    uint8_t  trimR;

    switch (c) {
    case 'a':
    case 'A':
        StopServoMotion();
        CommandServoCal(ClampPulseUs((int32_t)servoPulseUs - (int32_t)SERVO_FINE_STEP_US),
                        "fine -10us");
        break;

    case 'd':
    case 'D':
        StopServoMotion();
        CommandServoCal(ClampPulseUs((int32_t)servoPulseUs + (int32_t)SERVO_FINE_STEP_US),
                        "fine +10us");
        break;

    case 'j':
    case 'J':
        StopServoMotion();
        CommandServoCal(ClampPulseUs((int32_t)servoPulseUs - (int32_t)SERVO_COARSE_STEP_US),
                        "coarse -50us");
        break;

    case 'l':
    case 'L':
        StopServoMotion();
        CommandServoCal(ClampPulseUs((int32_t)servoPulseUs + (int32_t)SERVO_COARSE_STEP_US),
                        "coarse +50us");
        break;

    case 'h':
    case 'H':
        StopServoMotion();
        servoStartUs = servoPulseUs;
        ClampServoDeltaForStart();
        printf("[%lu ms] SERVO START SAVED: START=%u us (~%u deg) | OPEN=%u us | MOVE=%+d us (~%+d deg)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)servoStartUs,
                (unsigned int)UsToApproxDeg(servoStartUs),
                (unsigned int)GetServoOpenUs(),
                (int)servoDeltaUs,
                (int)DeltaUsToApproxDeg(servoDeltaUs));
        break;

    case 'e':
    case 'E':
        StopServoMotion();
        servoDeltaUs = (int16_t)((int32_t)servoPulseUs - (int32_t)servoStartUs);
        ClampServoDeltaForStart();
        printf("[%lu ms] SERVO OPEN SAVED: START=%u us | OPEN=%u us | MOVE=%+d us (~%+d deg)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)servoStartUs,
                (unsigned int)GetServoOpenUs(),
                (int)servoDeltaUs,
                (int)DeltaUsToApproxDeg(servoDeltaUs));
        break;

    case '-':
    case '_':
        AdjustServoMoveDelta(-SERVO_FINE_STEP_US, "move -10us");
        break;

    case '+':
    case '=':
        AdjustServoMoveDelta(+SERVO_FINE_STEP_US, "move +10us");
        break;

    case '[':
        AdjustServoMoveDelta(-SERVO_COARSE_STEP_US, "move -50us");
        break;

    case ']':
        AdjustServoMoveDelta(+SERVO_COARSE_STEP_US, "move +50us");
        break;

    case 'i':
    case 'I':
        StopServoMotion();
        servoDeltaUs = (int16_t)(-servoDeltaUs);
        ClampServoDeltaForStart();
        printf("[%lu ms] SERVO MOVE INVERTED: START=%u | OPEN=%u | MOVE=%+d us (~%+d deg)\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)servoStartUs,
                (unsigned int)GetServoOpenUs(),
                (int)servoDeltaUs,
                (int)DeltaUsToApproxDeg(servoDeltaUs));
        break;

    case '0':
        StopServoMotion();
        CommandServoCal(servoStartUs, "goto START");
        break;

    case 'g':
    case 'G':
        StopServoMotion();
        openUs = GetServoOpenUs();
        {
            uint16_t distStart = (servoPulseUs >= servoStartUs)
                                 ? (servoPulseUs - servoStartUs) : (servoStartUs - servoPulseUs);
            uint16_t distOpen  = (servoPulseUs >= openUs)
                                 ? (servoPulseUs - openUs) : (openUs - servoPulseUs);
            uint16_t target    = (distStart <= distOpen) ? openUs : servoStartUs;
            CommandServoCal(target, (target == openUs) ? "goto OPEN" : "goto START");
        }
        break;

    case 't':
    case 'T':
        StopServoMotion();
        openUs = GetServoOpenUs();
        {
            uint16_t curUs      = Sluggy_GetFeederServoCurrentUs();
            uint16_t openWaitMs = (uint16_t)(ComputeRampMs(curUs, openUs,
                                                           ComputeStepForMove(curUs, openUs))
                                             + SERVO_OPEN_DWELL_MS);
            servoMotionMode = SERVO_MODE_ONE_SHOT;
            CommandServoCal(openUs, "1-ball shot OPEN");
            ES_Timer_InitTimer(SERVO_SWEEP_TIMER, openWaitMs);
        }
        break;

    case 'w':
    case 'W':
        ToggleServoAutoShots();
        break;

    case '1':
        AdjustServoOpenSpeed(-1);
        break;

    case '2':
        AdjustServoOpenSpeed(+1);
        break;

    case ',':
    case '<':
        AdjustServoBackSpeed(-1);
        break;

    case '.':
    case '>':
        AdjustServoBackSpeed(+1);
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
        printf("[%lu ms] BOTH FLYWHEELS (A=Y10, B=X11): cmd %u%% -> eff L=%u%% R=%u%%\r\n",
                (unsigned long)ES_Timer_GetTime(),
                (unsigned int)cmdA,
                (unsigned int)EffectiveFlyPercent(cmdA, trimL),
                (unsigned int)EffectiveFlyPercent(cmdB, trimR));
        break;

    case 'c':
    case 'C':
        PrintServoCalibrationSummary();
        break;

    case 'r':
    case 'R':
        StopServoMotion();
        servoStartUs = GATE_HOLD_US;
        servoDeltaUs = GATE_DEFAULT_DELTA_US;
        Sluggy_SetFeederServoSpeeds(GATE_OPEN_STEP_US_10MS, GATE_CLOSE_STEP_US_10MS);
        CommandServoCal(servoStartUs, "reset default");
        break;

    case 'm':
    case 'M':
    case '?':
        PrintServoMenu();
        break;

    case 'x':
    case 'X':
    case ' ':
        StopAllActuatorsSafe();
        printf("[%lu ms] >>> EMERGENCY STOP: All motors/flywheels/fan OFF, servo -> START (%u us)\r\n",
                (unsigned long)ES_Timer_GetTime(), (unsigned int)servoStartUs);
        break;

    case 'q':
    case 'Q':
        StopServoMotion();
        inServoMenu = FALSE;
        PrintMenu();
        break;

    default:
        break;
    }
}

static void HandleMenuKey(char c)
{
    uint8_t cmdA;
    uint8_t cmdB;
    uint8_t trimL;
    uint8_t trimR;

    if (inServoMenu) {
        HandleServoMenuKey(c);
        return;
    }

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

    case 'v':
    case 'V':
        inServoMenu = TRUE;
        PrintServoMenu();
        break;

    case 'g':
    case 'G': {
        uint16_t openUs = GetServoOpenUs();
        uint16_t distStart;
        uint16_t distOpen;
        uint16_t target;

        StopServoMotion();
        distStart = (servoPulseUs >= servoStartUs)
                    ? (servoPulseUs - servoStartUs) : (servoStartUs - servoPulseUs);
        distOpen  = (servoPulseUs >= openUs)
                    ? (servoPulseUs - openUs) : (openUs - servoPulseUs);
        target    = (distStart <= distOpen) ? openUs : servoStartUs;
        CommandServoCal(target, "toggle 'g'");
        break;
    }

    case 'w':
    case 'W':
        ToggleServoAutoShots();
        break;

    case 'a':
    case 'A':
        StopServoMotion();
        CommandServoCal(ClampPulseUs((int32_t)servoPulseUs - (int32_t)SERVO_NUDGE_US),
                        "nudge 'a'");
        break;

    case 'd':
    case 'D':
        StopServoMotion();
        CommandServoCal(ClampPulseUs((int32_t)servoPulseUs + (int32_t)SERVO_NUDGE_US),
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
        printf("[%lu ms] >>> EMERGENCY STOP: All motors/flywheels/fan OFF, gate -> START (%u us)\r\n",
                (unsigned long)ES_Timer_GetTime(), (unsigned int)servoStartUs);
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
    servoStartUs = GATE_HOLD_US;
    servoDeltaUs = GATE_DEFAULT_DELTA_US;
    inServoMenu  = FALSE;
    StopAllActuatorsSafe();

    totalEvents     = 0;
    cachedBumpMask  = Sluggy_ReadBumpersRaw();
    cachedTapeMask  = Sluggy_GetCachedTapeMask();
    cachedBeacon    = Sluggy_ReadBeaconDigitalRaw();
    cachedBannerSt  = 0;
    cachedTrackWire = 0;
    dashboardAuto   = FALSE;
    RefreshLEDs();

    printf("\r\n*** SLUGGY POTTER CUMULATIVE SENSOR + MOTOR + SERVO TEST MENU ***\r\n");
    printf("Pull JP7 for Banks 2 & 3! Motors/Flywheels/Gate start IDLE SAFE.\r\n");
    printf("  Bumpers  : FR=X06, FL=X08, RR=X05, RL=X10 (10k pull-ups to 3.3V)\r\n");
    printf("  Beacon   : Z07 (digital detect, active=%s)\r\n", BEACON_ACTIVE_LOW ? "LOW" : "HIGH");
    printf("  Floor    : FL=V05, FR=V07, RL=W03, RR=W05 (enabled=0x%02X)\r\n", TAPE_ENABLED_MASK);
    printf("  Top Ban. : L=V04, R=V08 | TrackWire(V03): %s\r\n", HAS_TRACK_WIRE ? "ENABLED" : "OFF");
    printf("  Drive L  : ENB=Y12 (IN3=Y09, IN4=Y11) | Drive R: ENA=Z06 (IN1=Z03, IN2=Z05)\r\n");
    printf("  Flywheels: A=Y10(1.8ohm trim=%u%%), B=X11(2.3ohm trim=%u%%) | Gate: Y07 (START=%u OPEN=%u us)\r\n",
            (unsigned int)Sluggy_GetLeftShooterTrim(),
            (unsigned int)Sluggy_GetRightShooterTrim(),
            (unsigned int)servoStartUs,
            (unsigned int)GetServoOpenUs());
    PrintMenu();

    ES_Timer_InitTimer(MOTOR_KEY_TIMER, KEY_POLL_PERIOD_MS);
    if (dashboardAuto) {
        ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);
    }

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
        if (dashboardAuto) {
            ES_Timer_InitTimer(TEST_DASHBOARD_TIMER, DASHBOARD_PERIOD_MS);
        }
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
            if (servoMotionMode == SERVO_MODE_ONE_SHOT) {
                servoMotionMode = SERVO_MODE_IDLE;
                CommandServoCal(servoStartUs, "shot return");
            } else if (servoMotionMode == SERVO_MODE_SWEEP) {
                uint16_t openUs    = GetServoOpenUs();
                uint16_t curUs     = Sluggy_GetFeederServoCurrentUs();
                uint16_t distStart = (servoPulseUs >= servoStartUs)
                                     ? (servoPulseUs - servoStartUs) : (servoStartUs - servoPulseUs);
                uint16_t distOpen  = (servoPulseUs >= openUs)
                                     ? (servoPulseUs - openUs) : (openUs - servoPulseUs);
                if (distOpen < distStart) {
                    uint16_t returnWaitMs = (uint16_t)(ComputeRampMs(curUs, servoStartUs,
                                                                     ComputeStepForMove(curUs, servoStartUs))
                                                       + SERVO_SHOT_DELAY_MS);
                    CommandServoCal(servoStartUs, "auto shot START");
                    ES_Timer_InitTimer(SERVO_SWEEP_TIMER, returnWaitMs);
                } else {
                    uint16_t openWaitMs = (uint16_t)(ComputeRampMs(curUs, openUs,
                                                                   ComputeStepForMove(curUs, openUs))
                                                     + SERVO_OPEN_DWELL_MS);
                    CommandServoCal(openUs, "auto shot OPEN");
                    ES_Timer_InitTimer(SERVO_SWEEP_TIMER, openWaitMs);
                }
            }
        }
        break;

    case BUMP_PRESSED:
    case BUMP_RELEASED:
        totalEvents++;
        cachedBumpMask = (uint8_t)ThisEvent.EventParam;
        RefreshLEDs();
        printf("[%lu ms] EVENT: %-16s | mask=0x%X [FR:%u FL:%u RR:%u RL:%u]\r\n",
                (unsigned long)ES_Timer_GetTime(),
                EventNames[ThisEvent.EventType],
                cachedBumpMask,
                (cachedBumpMask & BUMP_FR_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_FL_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_RR_MASK) ? 1 : 0,
                (cachedBumpMask & BUMP_RL_MASK) ? 1 : 0);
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
