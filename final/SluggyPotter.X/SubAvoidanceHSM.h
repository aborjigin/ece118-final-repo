/****************************************************************************
 * File:   SubAvoidanceHSM.h
 * Description:
 *   Sub-HSM for bumper collision recovery and inward-arc obstacle bypass,
 *   guaranteeing contact is broken well inside the 5-second rule while
 *   keeping the robot safely inside the 2 in. black perimeter boundary.
 ****************************************************************************/

#ifndef SUB_AVOIDANCE_HSM_H
#define SUB_AVOIDANCE_HSM_H

#include "ES_Configure.h"
#include "ES_Events.h"

typedef enum {
    AVOID_REASON_BUMP,
    AVOID_REASON_TAPE
} AvoidReason_t;

uint8_t InitSubAvoidanceHSM(void);
void SubAvoidance_SetTrigger(AvoidReason_t reason, uint16_t mask);
ES_Event RunSubAvoidanceHSM(ES_Event ThisEvent);

#endif /* SUB_AVOIDANCE_HSM_H */
