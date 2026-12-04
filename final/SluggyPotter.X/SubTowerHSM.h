/****************************************************************************
 * File:   SubTowerHSM.h
 * Description:
 *   Sub-HSM for Track-Wire-Free (or V-3 Track-Wire-Gated) Slime Tower locking:
 *   Reverse Pre-Scan -> Slow CW Rim & Banner Crawl -> Dual-Sensor Closed-Loop
 *   Banner Centering (V-4 Left + V-8 Right straddling shooter centerline) ->
 *   2-Ball 45-deg MG90S Burst -> 1.4 s Leave Cooldown to reach the next tower.
 ****************************************************************************/

#ifndef SUB_TOWER_HSM_H
#define SUB_TOWER_HSM_H

#include <stdint.h>
#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSubTowerHSM(void);
ES_Event RunSubTowerHSM(ES_Event ThisEvent);

/**
 * @brief Returns TRUE if the front-left floor sensor was outside the perimeter
 *        tape when SubTowerHSM finished or aborted.
 */
uint8_t SubTower_IsFrontOutside(void);

/**
 * @brief Next InitSubTowerHSM() was requested during a perimeter corner turn.
 *        fireNow starts at the shot; otherwise the crawl begins without treating
 *        the mid-turn tape sample as an immediate abort.
 */
void SubTower_NotifyFromCorner(uint8_t fireNow);

#endif /* SUB_TOWER_HSM_H */
