# Sluggy Potter & the Philosopher's Slime — Full Robot & ES_Framework Project

Clean, from-scratch MPLAB X + `ES_Framework` codebase for **ECE-118/218 (Fall 2026)** on the ChipKit Uno32 (`PIC32MX320F128H`), matched to the **Nov 24 Uno32 Wiring Plan** and two-deck left-shooting CAD assembly. Zero Lab 0 Roach files or references exist anywhere in the project.

---

## Project Architecture

| File                         | Role in ES_Framework                                                                                                                                                                                                                                                                                              |
|------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `ES_Configure.h`             | Master configuration: events (`ES_EventTyp_t`), event checkers, timers (`0`–`10`), services, and mode toggles (`BENCH_TEST_ALL`, `BENCH_TEST_MOTORS`, `BENCH_TEST_LANE_TOWER`, or Full Autonomous Mode).                                                                                                         |
| `SluggyMain.c`               | Entry point: initializes `BOARD_Init()`, `Sluggy_Init()`, `ES_Initialize()`, and `ES_Run()`.                                                                                                                                                                                                                      |
| `SluggyHardware.h/.c`        | Centralized HAL matching the Uno32 wiring plan: Drive L298N #1, hardwired Dual Flywheel L298N #2, `45°`-clamped MG90S gate servo (`1500–1950 us`), `PORT_X` bumpers (`LED_BANK1 \| LED_BANK3` only), `Z-07` digital beacon, floor tape, dual top banner (`V-4` Left & `V-8` Right), optional `V-3` track wire. |
| `SensorService.h/.c`         | **Service 1:** 10 ms periodic debouncer (`SENSOR_POLL_TIMER`) for 4× `PORT_X` bumpers (30 ms debounce) and `Z-07` digital-only 2 kHz beacon (20 ms debounce).                                                                                                                                                      |
| `SluggyEventCheckers.h/.c`   | Hysteresis-protected checkers: `CheckTapeSensors()` (4 populated floor sensors on `V-5, V-7, W-3, W-5`), `CheckBannerAndTower()` (2-stage bright-tower vs. dual `V-4` Left / `V-8` Right dark banner mask), and optional `CheckTrackWire()` (`V-3`).                                                               |
| `SluggyHSM.h/.c`             | **Service 2 (Top-Level HSM):** Coordinates `OpponentStrikeState` → `PerimeterSearchState` → `EngageTowerState`, `AvoidanceState` (`< 3.0 s` collision watchdog), `DoneState`, `120 s` `MATCH_TIMER`, and 10-ball ammo budget.                                                                                     |
| `SubOpponentHSM.h/.c`        | **Sub-HSM:** 360° scan, digital `Z-07` lobe-bisection aiming, fixed `OPP_SHOOTER_PWM` (`75%`), and 3-ball `45°` MG90S gate burst.                                                                                                                                                                                 |
| `SubPerimeterHSM.h/.c`       | **Sub-HSM:** Pure event-driven `ES_Framework` clockwise perimeter follower (`FL`, `FC`, `FR`, `RC`) on `TAPE_DETECTED`/`TAPE_CLEARED` with dedicated `PERIM_STATE_TIMER` (`12`) & `PERIM_STEER_TIMER` (`11`), angle-aware entry (`EntryAdvance`/`BackOff`/`EntryTurnCW`/`EntryPivotCW`/`EntryStep`), 90° CW corner turns, and center `+` cross escape. |
| `SubTowerHSM.h/.c`           | **Sub-HSM:** Dual-sensor tower/banner centering (`Tower_ReversePreScan` → `Tower_CrawlFindRim` → `Tower_CrawlFindBanner` → `Tower_CenterDualSensor` on `V-4`/`V-8` → `2`-ball burst → `1.4 s` `TOWER_COOLDOWN_TIMER`).                                                                                           |
| `SubAvoidanceHSM.h/.c`       | **Sub-HSM:** Bumper breakaway and inward-arc obstacle bypass (`< 5 s` rule).                                                                                                                                                                                                                                      |
| `CumulativeTestService.h/.c` | **Bench-Test (**`#define BENCH_TEST_ALL`**):** Unified live dashboard + instant event trace for all bumpers, digital `Z-07` beacon, 4× floor tape, dual `V-4`/`V-8` top banner, optional `V-3`, and battery.                                                                                                       |
| `MotorTestService.h/.c`      | **Bench-Test (**`#define BENCH_TEST_MOTORS`**):** `'s'` cycles Drive L/R + Dual Flywheels; `'r'` / `'w'` / `'a'` / `'d'` test the `45°`-clamped MG90S gate (`1500..1950 us`); `'x'`/`SPACE` emergency stops.                                                                                                      |

---

## Uno32 I/O Board Mandatory Jumper & Hardware Checklist

1. `JP7` **(**`LED CONTROL` **on Uno32 I/O Board):** **REMOVE the Bank 2 jumper** so Bank 2 yellow LEDs do not drive `X-07..X-10` bumper inputs. (Software initializes **only** `LED_BANK1 | LED_BANK3`.)
2. `J2` **(**`SPI_CHOICE` **on Uno32 I/O Board):** Set **BOTH jumpers UP (**`SPI MASTER`**)** so `X-07` (`RG7`) and `X-09` (`RG8`) match `IO_Ports.h`.
3. `JP4` **(**`PWM5` **on lower ChipKit Uno32):** Verify `JP4` **selects** `OC5/PWM` so `X-11` (`RD4`) drives Flywheel B (`ENB`).
4. `JP1` **(**`Remote Power` **on lower PDB):** Wire your mandatory **Remote Power Switch** across `JP1` center + outer pin.
5. **Clamp Protection Rule:** Always power via `J1` battery (`6–30 V`) when sensors/motors are connected — `TL7726` pin clamps only protect the PIC32 when `J1` is powered.
6. **External Bumper Pull-Ups:** Wire each `V-156-1C25` switch with `COM → GND`, `NO → X-07..X-10`, and a `10 kΩ` **pull-up resistor to** `3.3 V` (`X-08` / `RF6` has no internal PIC32 `CN` pull-up).
7. **MG90S Gate Servo (**`Y-07`**)** `45°` **Stroke Limit:** Power `+5 V` & `GND` from the PDB `5 V` rail. All pulse commands are **hard-clamped inside** `Sluggy_SetFeederServo()` **to** `[1500..1950 us]` **(**`45°` **max)** so the gate never stalls against the chute.
8. **Self-Beacon Shielding (**`Z-07`**):** Put an opaque black disk under your own `2 kHz` IR beacon and recess your left-facing `Z-07` beacon sensor `1.0"–1.5"` in a black vertical-slit tube.

---

## Pinout Map (Updated Digital Beacon + Dual Top Banner)

| Subsystem                        | Signal                       | Uno32 Pin                | Notes                                                    |
|----------------------------------|------------------------------|--------------------------|----------------------------------------------------------|
| **Drive L298N #1 (Left Wheel)**  | `ENB` PWM, `IN3`, `IN4`      | `Y-12`, `Y-09`, `Y-11`   | Remove `ENB` jumper on L298N #1                          |
| **Drive L298N #1 (Right Wheel)** | `ENA` PWM, `IN1`, `IN2`      | `Z-06`, `Z-03`, `Z-05`   | Remove `ENA` jumper on L298N #1                          |
| **Flywheels L298N #2**           | `ENA` (A PWM), `ENB` (B PWM) | `Y-10`, `X-11`           | `IN1–IN4` hard-wired opposite; check `JP4`               |
| **MG90S Gate Servo**             | Control Signal (`45°` max)   | `Y-07`                   | Clamped `[1500..1950 us]` (`+5 V` PDB)                   |
| **4× Bumpers**                   | `FR`, `FL`, `RR`, `RL`       | `X-07, X-08, X-09, X-10` | Active-LOW (`10 kΩ` pull-ups to `3.3 V`)                 |
| **2 kHz Beacon**                 | Digital `OUT` (Detect / Clear)| `Z-07`                  | Coaxial left-facing; digital-only lobe bisection         |
| **Top Banner Tape ×2**           | Left (Lead), Right (Trail)   | `V-4`, `V-8`             | Straddles shooter centerline; closed-loop `0x03` lock    |
| **Front Floor Tape**             | `FL`, `(FC spare)`, `FR`     | `V-5`, `(V-6)`, `V-7`    | Controlled by `TAPE_ENABLED_MASK`                        |
| **Rear Floor Tape**              | `RL`, `(RC spare)`, `RR`     | `W-3`, `(W-4)`, `W-5`    | Controlled by `TAPE_ENABLED_MASK`                        |
| **Track Wire (Optional)**        | `24–26 kHz` Peak ADC         | `V-3`                    | Disabled by default (`#define HAS_TRACK_WIRE 0`)         |
| **Fan MOSFET (Optional)**        | Gate On/Off                  | `Z-11`                   | Initialized LOW                                          |

---

## Building, Bench-Testing & Calibration Workflow

1. **Select Mode in** `ES_Configure.h`**:**
   - `#define BENCH_TEST_ALL` → Verify all bumpers, digital `Z-07` beacon, `V-5/V-7/W-3/W-5` black vs. white tape, and dual `V-4` / `V-8` open air vs. tower body vs. black banner at `1.5"–3.5"` overhang standoff.
   - `#define BENCH_TEST_MOTORS` → Verify drive polarities (`'s'`), counter-rotating flywheels, and `45°` MG90S gate throw (`'r'` / `'w'` / `'a'` / `'d'`).
   - `#define BENCH_TEST_LANE_TOWER` → Autonomous **Lane-Keep + Tower** test only (skips `OpponentStrikeState`, runs without the 120 s cutoff or ammo stop, logs bumps on `LED_BANK1` & serial, reacts forward, ignores wheel reaction while backing up).
   - Comment out all three macros → Build **Full Autonomous Competition Mode** (`dist/default/production/SluggyPotter.X.production.hex`, linked with `../../ECE118/bootloader320.ld`).
2. **Calibrate Constants in** `SluggyHardware.h` **& SubHSMs:**
   - Update `TAPE_HIGH_THRESH` / `TAPE_LOW_THRESH`, `TOWER_BRIGHT_*` / `BANNER_DARK_*`, `BANNER_SWAP_LR`, `OPP_SHOOTER_PWM`, `TOWER_SHOOTER_PWM`, `GATE_HOLD_US` / `GATE_FEED_US` (maintaining `<= 450 us` delta!), and `90°` turn durations on the quarter-field.
