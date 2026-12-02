/****************************************************************************
 * File:   SubTowerHSM.h
 * Description:
 *   Sub-HSM for Track-Wire-Free (or V-3 Track-Wire-Gated) Slime Tower locking:
 *   Reverse Pre-Scan -> Slow CW Rim & Banner Crawl -> Two-Edge Forward/Reverse
 *   Banner Scan & Midpoint Centering -> 2-Ball 45-deg MG90S Burst ->
 *   1.4 s Leave Cooldown to reach the next distinct tower.
 ****************************************************************************/

#ifndef SUB_TOWER_HSM_H
#define SUB_TOWER_HSM_H

#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSubTowerHSM(void);
ES_Event RunSubTowerHSM(ES_Event ThisEvent);

#endif /* SUB_TOWER_HSM_H */
