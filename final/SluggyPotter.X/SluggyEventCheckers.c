/****************************************************************************
 * File:   SluggyEventCheckers.c
 * Description:
 *   Atomic, hysteresis-protected event checkers for Sluggy Potter:
 *     - CheckTapeSensors()   : Evaluates populated floor tape sensors
 *                              (TAPE_ENABLED_MASK = FL, FR, RL, RR) on V/W.
 *     - CheckBannerAndTower(): Dual-contrast V-4 (Left) + V-8 (Right) detector
 *                              distinguishing empty open air from reflective
 *                              Slime Tower body (TOWER_BODY_SEEN) and the dark
 *                              vertical banner notch (BANNER_FOUND / BANNER_LOST
 *                              with 2-bit bitmask param: bit0=V4, bit1=V8).
 *     - CheckTrackWire()     : Optional V-3 track wire detector (HAS_TRACK_WIRE).
 *
 *   Note: 4x Bumpers (X-07..X-10) and Z-07 Digital Beacon are debounced in
 *         SensorService.c on SENSOR_POLL_TIMER (10 ms).
 ****************************************************************************/

#include "ES_Configure.h"
#include "ES_Events.h"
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

static uint8_t cachedTapeMask   = 0x00;
static uint8_t cachedBannerMask = 0x00;
static uint8_t inTowerSurface   = FALSE;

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

static uint8_t UpdateBannerBit(uint16_t val, uint8_t wasDark)
{
    if (!wasDark && IsBannerDarkEnter(val)) {
        return 1;
    } else if (wasDark && IsBannerDarkExit(val)) {
        return 0;
    }
    return wasDark;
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
        uint16_t leftVal  = Sluggy_ReadBannerLeft();
        uint16_t rightVal = Sluggy_ReadBannerRight();
        uint8_t  newMask  = 0x00;

        inTowerSurface = TRUE;
        if (UpdateBannerBit(leftVal, (cachedBannerMask & BANNER_LEFT_MASK) != 0)) {
            newMask |= BANNER_LEFT_MASK;
        }
        if (UpdateBannerBit(rightVal, (cachedBannerMask & BANNER_RIGHT_MASK) != 0)) {
            newMask |= BANNER_RIGHT_MASK;
        }
        cachedBannerMask = newMask;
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
    uint8_t returnVal  = FALSE;
    uint16_t leftVal   = Sluggy_ReadBannerLeft();
    uint16_t rightVal  = Sluggy_ReadBannerRight();

    if (!inTowerSurface) {
        // Waiting for either top sensor (V-4 or V-8) to enter reflective tower face
        if (IsTowerBright(leftVal) || IsTowerBright(rightVal)) {
            inTowerSurface   = TRUE;
            cachedBannerMask = 0x00;
            thisEvent.EventType  = TOWER_BODY_SEEN;
            thisEvent.EventParam = (leftVal <= rightVal) ? leftVal : rightVal;
            returnVal = TRUE;
        }
    } else {
        uint8_t newMask = 0x00;
        if (UpdateBannerBit(leftVal, (cachedBannerMask & BANNER_LEFT_MASK) != 0)) {
            newMask |= BANNER_LEFT_MASK;
        }
        if (UpdateBannerBit(rightVal, (cachedBannerMask & BANNER_RIGHT_MASK) != 0)) {
            newMask |= BANNER_RIGHT_MASK;
        }

        if (newMask != cachedBannerMask) {
            cachedBannerMask     = newMask;
            thisEvent.EventType  = (newMask != 0) ? BANNER_FOUND : BANNER_LOST;
            thisEvent.EventParam = newMask;
            returnVal = TRUE;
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
