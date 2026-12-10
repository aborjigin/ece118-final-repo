// Spin for the beacon and fire 2 shots.

#ifndef SUB_OPPONENT_HSM_H
#define SUB_OPPONENT_HSM_H

#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSubOpponentHSM(uint8_t onLeadingEdge);
ES_Event RunSubOpponentHSM(ES_Event ThisEvent);

#endif /* SUB_OPPONENT_HSM_H */
