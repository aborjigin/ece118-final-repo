/****************************************************************************
 * File:   SubOpponentHSM.h
 * Description:
 *   Sub-HSM for locating, digital lobe-bisect aiming, and shooting the
 *   opponent robot via its 2 kHz IR beacon (Z-07 digital detect only).
 ****************************************************************************/

#ifndef SUB_OPPONENT_HSM_H
#define SUB_OPPONENT_HSM_H

#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSubOpponentHSM(uint8_t onLeadingEdge);
ES_Event RunSubOpponentHSM(ES_Event ThisEvent);

#endif /* SUB_OPPONENT_HSM_H */
