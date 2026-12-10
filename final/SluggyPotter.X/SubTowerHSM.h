// Back up on a stripe, shoot 2 balls, then drive past the tower.

#ifndef SUB_TOWER_HSM_H
#define SUB_TOWER_HSM_H

#include <stdint.h>
#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSubTowerHSM(void);
ES_Event RunSubTowerHSM(ES_Event ThisEvent);

uint8_t SubTower_IsFrontOutside(void);

#endif /* SUB_TOWER_HSM_H */
