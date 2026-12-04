/****************************************************************************
 * File:   SluggyEventCheckers.c
 * Description:
 *   Atomic, hysteresis-protected event checkers for Sluggy Potter:
 *     - CheckTapeSensors()   : Evaluates populated floor tape sensors
 *                              (TAPE_ENABLED_MASK = FL, FR, RL, RR) on V/W.
 *     - CheckBannerAndTower(): Dual-contrast Left top banner sensor (V-4, BANNER_LEFT_AD_PIN)
 *                              only — distinguishes empty open air from reflective
 *                              Slime Tower body (TOWER_BODY_SEEN) and the dark
 *                              vertical banner notch (BANNER_FOUND / BANNER_LOST
 *                              with EventParam = BANNER_LEFT_MASK or 0).
 *     - CheckTrackWire()     : Optional V-3 track wire detector (HAS_TRACK_WIRE).
 *
 *   Note: 4x Bumpers (X-07..X-10) and Z-07 Digital Beacon are debounced in
 *         SensorService.c on SENSOR_POLL_TIMER (10 ms).
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Events.h"
#include "ES_Timers.h"
#include "BOARD.h"
#include "AD.h"
#include "serial.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include TARGET_EVENT_HEADER

/*******************************************************************************
 * OPTIONAL STANDALONE EVENT CHECKER TEST HARNESS                              *
 ******************************************************************************/
//#define EVENTCHECKER_TEST
#ifdef EVENTCHECKER_TEST
#include <stdio.h>
#define SaveEvent(x) do { eventName = __func__; storedEvent = x; } while (0)
static const char *eventName;
static ES_Event storedEvent;
#endif

/*******************************************************************************
 * PRIVATE TYPES & MODULE VARIABLES                                            *
 ******************************************************************************/
typedef struct {
    uint8_t  mask;
    uint16_t adPin;
} TapeChannelDesc_t;

static const TapeChannelDesc_t TapeChannels[] = {
    { TAPE_FL_MASK, TAPE_FL_AD_PIN },
    { TAPE_FC_MASK, TAPE_FC_AD_PIN },
    { TAPE_FR_MASK, TAPE_FR_AD_PIN },
    { TAPE_RL_MASK, TAPE_RL_AD_PIN },
    { TAPE_RC_MASK, TAPE_RC_AD_PIN },
    { TAPE_RR_MASK, TAPE_RR_AD_PIN },
};

#define TOWER_BRIGHT_MIN_MS     35U
#define BANNER_DARK_MIN_MS      20U

static uint8_t  cachedTapeMask   = 0x00;
static uint8_t  cachedBannerMask = 0x00;
static uint8_t  inTowerSurface   = FALSE;
static uint8_t  sawBrightOnTower = FALSE;
static uint8_t  brightTiming     = FALSE;
static uint32_t brightStartMs    = 0;
static uint8_t  darkTiming       = FALSE;
static uint32_t darkStartMs      = 0;

/*******************************************************************************
 * PRIVATE HELPER FUNCTIONS                                                    *
 ******************************************************************************/

static uint8_t UpdateTapeBit(uint16_t adVal, uint8_t wasOnTape)
{
#if TAPE_DARK_IS_HIGH
    if (!wasOnTape && (adVal >= TAPE_HIGH_THRESH)) {
        return 1;
    } else if (wasOnTape && (adVal <= TAPE_LOW_THRESH)) {
        return 0;
    }
#else
    if (!wasOnTape && (adVal <= TAPE_LOW_THRESH)) {
        return 1;
    } else if (wasOnTape && (adVal >= TAPE_HIGH_THRESH)) {
        return 0;
    }
#endif
    return wasOnTape;
}

static uint8_t IsTowerBright(uint16_t val)
{
#if BANNER_DARK_IS_HIGH
    return (val <= TOWER_BRIGHT_ENTER_THRESH);
#else
    return (val >= TOWER_BRIGHT_ENTER_THRESH);
#endif
}

static uint8_t IsTowerBrightStay(uint16_t val)
{
#if BANNER_DARK_IS_HIGH
    return (val <= TOWER_BRIGHT_EXIT_THRESH);
#else
    return (val >= TOWER_BRIGHT_EXIT_THRESH);
#endif
}

static uint8_t IsBannerDarkEnter(uint16_t val)
{
#if BANNER_DARK_IS_HIGH
    return (val >= BANNER_DARK_ENTER_THRESH);
#else
    return (val <= BANNER_DARK_ENTER_THRESH);
#endif
}

static uint8_t IsBannerDarkExit(uint16_t val)
{
#if BANNER_DARK_IS_HIGH
    return (val <= BANNER_DARK_EXIT_THRESH);
#else
    return (val >= BANNER_DARK_EXIT_THRESH);
#endif
}

/*******************************************************************************
 * PUBLIC EVENT CHECKERS                                                       *
 ******************************************************************************/

uint8_t Sluggy_GetCachedTapeMask(void)
{
    return cachedTapeMask;
}

void BannerChecker_ResetTowerLatch(void)
{
    inTowerSurface   = FALSE;
    sawBrightOnTower = FALSE;
    brightTiming     = FALSE;
    darkTiming       = FALSE;
    cachedBannerMask = 0x00;
}

uint8_t Sluggy_GetCachedBannerMask(void)
{
    return cachedBannerMask;
}

uint8_t Sluggy_IsBannerActive(void)
{
    return (cachedBannerMask != 0);
}

void BannerChecker_EnableEdgeScanMode(uint8_t enable)
{
    if (enable != 0) {
        uint16_t leftVal = Sluggy_ReadBannerLeft();

        inTowerSurface   = TRUE;
        brightTiming     = FALSE;
        darkTiming       = FALSE;
        cachedBannerMask = 0x00;
        sawBrightOnTower = IsTowerBrightStay(leftVal) ? TRUE : FALSE;
    } else {
        BannerChecker_ResetTowerLatch();
    }
}

uint8_t CheckTapeSensors(void)
{
    uint8_t i;
    uint8_t curTapeMask = 0x00;
    ES_Event thisEvent;
    uint8_t returnVal = FALSE;

    for (i = 0; i < (uint8_t)(sizeof(TapeChannels) / sizeof(TapeChannels[0])); i++) {
        uint8_t bitMask = TapeChannels[i].mask;
        if (TAPE_ENABLED_MASK & bitMask) {
            uint16_t adVal = Sluggy_ReadTapeSensor(TapeChannels[i].adPin);
            if (UpdateTapeBit(adVal, (cachedTapeMask & bitMask) != 0)) {
                curTapeMask |= bitMask;
            }
        }
    }

    if (curTapeMask != cachedTapeMask) {
        uint8_t newlyDetected = curTapeMask & (~cachedTapeMask);
        thisEvent.EventType = (newlyDetected != 0) ? TAPE_DETECTED : TAPE_CLEARED;
        thisEvent.EventParam = curTapeMask;
        cachedTapeMask = curTapeMask;
        returnVal = TRUE;
#ifndef EVENTCHECKER_TEST
        TARGET_EVENT_POSTER(thisEvent);
#else
        SaveEvent(thisEvent);
#endif
    }
    return returnVal;
}

uint8_t CheckBannerAndTower(void)
{
    ES_Event thisEvent;
    uint8_t  returnVal = FALSE;
    uint16_t leftVal   = Sluggy_ReadBannerLeft();
    uint32_t nowMs     = ES_Timer_GetTime();

    if (!inTowerSurface) {
        // Wait for Left top banner sensor (V-4) to hold reflective tower face
        if (IsTowerBright(leftVal)) {
            if (!brightTiming) {
                brightTiming  = TRUE;
                brightStartMs = nowMs;
            } else if ((nowMs - brightStartMs) >= TOWER_BRIGHT_MIN_MS) {
                inTowerSurface       = TRUE;
                sawBrightOnTower     = TRUE;
                brightTiming         = FALSE;
                darkTiming           = FALSE;
                cachedBannerMask     = 0x00;
                thisEvent.EventType  = TOWER_BODY_SEEN;
                thisEvent.EventParam = leftVal;
                returnVal = TRUE;
            }
        } else if (!IsTowerBrightStay(leftVal)) {
            brightTiming = FALSE;
        }
    } else {
        if (IsTowerBrightStay(leftVal)) {
            sawBrightOnTower = TRUE;
            darkTiming       = FALSE;
            if ((cachedBannerMask != 0) && IsBannerDarkExit(leftVal)) {
                cachedBannerMask     = 0x00;
                thisEvent.EventType  = BANNER_LOST;
                thisEvent.EventParam = 0;
                returnVal = TRUE;
            }
        } else if (sawBrightOnTower && IsBannerDarkEnter(leftVal)) {
            if (cachedBannerMask == 0) {
                if (!darkTiming) {
                    darkTiming  = TRUE;
                    darkStartMs = nowMs;
                } else if ((nowMs - darkStartMs) >= BANNER_DARK_MIN_MS) {
                    darkTiming           = FALSE;
                    cachedBannerMask     = BANNER_LEFT_MASK;
                    thisEvent.EventType  = BANNER_FOUND;
                    thisEvent.EventParam = BANNER_LEFT_MASK;
                    returnVal = TRUE;
                }
            }
        } else {
            darkTiming = FALSE;
            if ((cachedBannerMask != 0) && IsBannerDarkExit(leftVal)) {
                cachedBannerMask     = 0x00;
                thisEvent.EventType  = BANNER_LOST;
                thisEvent.EventParam = 0;
                returnVal = TRUE;
            }
        }
    }

    if (returnVal == TRUE) {
#ifndef EVENTCHECKER_TEST
        TARGET_EVENT_POSTER(thisEvent);
#else
        SaveEvent(thisEvent);
#endif
    }
    return returnVal;
}

uint8_t CheckTrackWire(void)
{
#if HAS_TRACK_WIRE
    static ES_EventTyp_t lastEvent = TRACK_WIRE_LOST;
    ES_EventTyp_t curEvent = lastEvent;
    ES_Event thisEvent;
    uint8_t returnVal = FALSE;

    uint16_t wireVal = Sluggy_ReadTrackWire();

    if ((lastEvent == TRACK_WIRE_LOST) && (wireVal >= TRACK_WIRE_HIGH_THRESH)) {
        curEvent = TRACK_WIRE_FOUND;
    } else if ((lastEvent == TRACK_WIRE_FOUND) && (wireVal <= TRACK_WIRE_LOW_THRESH)) {
        curEvent = TRACK_WIRE_LOST;
    }

    if (curEvent != lastEvent) {
        thisEvent.EventType  = curEvent;
        thisEvent.EventParam = wireVal;
        lastEvent = curEvent;
        returnVal = TRUE;
#ifndef EVENTCHECKER_TEST
        TARGET_EVENT_POSTER(thisEvent);
#else
        SaveEvent(thisEvent);
#endif
    }
    return returnVal;
#else
    return FALSE;
#endif
}

uint8_t CheckNoOp(void)
{
    return FALSE;
}

/*******************************************************************************
 * STANDALONE EVENT CHECKER TEST HARNESS                                       *
 ******************************************************************************/
#ifdef EVENTCHECKER_TEST
static uint8_t (*EventList[])(void) = {EVENT_CHECK_LIST};

static void PrintEvent(void)
{
    printf("\r\nFunc: %s\tEvent: %s\tParam: 0x%X",
            eventName, EventNames[storedEvent.EventType], storedEvent.EventParam);
}

void main(void)
{
    int i;
    BOARD_Init();
    ES_Timer_Init();
    Sluggy_Init();

    printf("\r\nSluggy EventChecker Test Harness (%s)\r\n", __FILE__);

    while (1) {
        if (IsTransmitEmpty()) {
            for (i = 0; i < (int)(sizeof(EventList) / sizeof(EventList[0])); i++) {
                if (EventList[i]() == TRUE) {
                    PrintEvent();
                    break;
                }
            }
        }
    }
}
#endif
