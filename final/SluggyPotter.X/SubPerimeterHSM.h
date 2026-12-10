// Search for the tape and follow it clockwise.

#ifndef SUB_PERIMETER_HSM_H
#define SUB_PERIMETER_HSM_H

#include <stdint.h>
#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSubPerimeterHSM(uint8_t resumeFollowing);
ES_Event RunSubPerimeterHSM(ES_Event ThisEvent);
uint8_t SubPerimeter_Steer(uint8_t tapeMask, int8_t speed);
uint8_t SubPerimeter_IsWallStable(void);
uint8_t SubPerimeter_CanEngageBanner(void);

#endif /* SUB_PERIMETER_HSM_H */
