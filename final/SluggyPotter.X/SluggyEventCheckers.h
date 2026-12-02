/****************************************************************************
 * File:   SluggyEventCheckers.h
 * Description:
 *   Public prototypes for the atomic, hysteresis-protected Event Checkers
 *   polled by the ES_Framework main loop:
 *     - Floor Black-Tape Sensors (TAPE_ENABLED_MASK on PORT_V & PORT_W)
 *     - Top Banner Optical Detector (V-8: TOWER_BODY_SEEN / BANNER_FOUND)
 *     - Optional 24-26 kHz Track Wire Detector (V-3 when HAS_TRACK_WIRE = 1)
 ****************************************************************************/

#ifndef SLUGGY_EVENT_CHECKERS_H
#define SLUGGY_EVENT_CHECKERS_H

#include <stdint.h>

/**
 * @brief Checks populated floor tape sensors (TAPE_ENABLED_MASK) with
 *        per-sensor hysteresis. Posts TAPE_DETECTED / TAPE_CLEARED.
 */
uint8_t CheckTapeSensors(void);

/**
 * @brief Returns the latest hysteresis-filtered 6-bit floor tape mask.
 */
uint8_t Sluggy_GetCachedTapeMask(void);

/**
 * @brief Two-stage optical hysteresis detector on V-8 (left-facing top sensor):
 *        - Detects reflective Slime Tower surface -> TOWER_BODY_SEEN
 *        - Detects dark vertical banner notch while on tower -> BANNER_FOUND / BANNER_LOST
 */
uint8_t CheckBannerAndTower(void);

/**
 * @brief Resets the V-8 tower/banner surface latch between passes or towers.
 */
void BannerChecker_ResetTowerLatch(void);

/**
 * @brief Returns TRUE if V-8 is currently inside the dark banner notch latch.
 */
uint8_t Sluggy_IsBannerActive(void);

/**
 * @brief Enables/disables edge-scan mode on V-8 so CheckBannerAndTower() keeps
 *        inTowerSurface latched TRUE across forward & reverse edge crossings.
 */
void BannerChecker_EnableEdgeScanMode(uint8_t enable);

/**
 * @brief Checks optional 24-26 kHz track wire detector on V-3 (when HAS_TRACK_WIRE = 1).
 *        Returns FALSE immediately when HAS_TRACK_WIRE == 0.
 */
uint8_t CheckTrackWire(void);

/**
 * @brief No-op event checker used during motor-only bench testing.
 */
uint8_t CheckNoOp(void);

#endif /* SLUGGY_EVENT_CHECKERS_H */
