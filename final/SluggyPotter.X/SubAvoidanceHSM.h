// Break bumper contact, then resume driving.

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
