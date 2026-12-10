// Top-level match state machine.

#ifndef SLUGGY_HSM_H
#define SLUGGY_HSM_H

#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSluggyHSM(uint8_t Priority);
uint8_t PostSluggyHSM(ES_Event ThisEvent);
ES_Event RunSluggyHSM(ES_Event ThisEvent);

#endif /* SLUGGY_HSM_H */
