/****************************************************************************
 * File:   SluggyEventCheckers.h
 * Description:
 *   Public prototypes for the atomic, hysteresis-protected Event Checkers
 *   polled by the ES_Framework main loop:
 *     - Floor Black-Tape Sensors (TAPE_ENABLED_MASK on PORT_V & PORT_W)
 *     - Single Top Left Banner Optical Sensor (V-4)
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
 * @brief Two-stage optical hysteresis + persistence detector on Left sensor V-4:
 *        - Detects reflective Slime Tower surface -> TOWER_BODY_SEEN
 *        - Detects dark vertical banner notch on tower -> BANNER_FOUND / BANNER_LOST
 *          with EventParam = BANNER_LEFT_MASK (bit0=V4 Left) or 0.
 */
uint8_t CheckBannerAndTower(void);

/**
 * @brief Resets the V-4 tower/banner surface latch between passes or towers.
 */
void BannerChecker_ResetTowerLatch(void);

/**
 * @brief Returns latest banner mask (bit0=V4 Left).
 */
uint8_t Sluggy_GetCachedBannerMask(void);

/**
 * @brief Returns TRUE if V-4 is inside the dark banner notch latch.
 */
uint8_t Sluggy_IsBannerActive(void);

/**
 * @brief Enables/disables edge-scan mode on V-4 so CheckBannerAndTower() keeps
 *        inTowerSurface latched TRUE while crawling onto the tower banner.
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
