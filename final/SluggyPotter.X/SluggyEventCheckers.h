// Tape, banner, and track-wire event checkers.

#ifndef SLUGGY_EVENT_CHECKERS_H
#define SLUGGY_EVENT_CHECKERS_H

#include <stdint.h>

uint8_t CheckTapeSensors(void);
uint8_t Sluggy_GetCachedTapeMask(void);
uint8_t CheckBannerAndTower(void);
void BannerChecker_ResetTowerLatch(void);

uint8_t Sluggy_GetCachedBannerMask(void);
uint8_t Sluggy_IsBannerActive(void);
void BannerChecker_EnableEdgeScanMode(uint8_t enable);
uint8_t CheckTrackWire(void);
uint8_t CheckNoOp(void);

#endif /* SLUGGY_EVENT_CHECKERS_H */
