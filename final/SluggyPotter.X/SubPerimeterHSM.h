/****************************************************************************
 * File:   SubPerimeterHSM.h
 * Description:
 *   Event-driven ES_Framework Sub-HSM for clockwise perimeter tape capture
 *   and following using 3 front tape sensors (FL=V05, FC=V06, FR=V07) and
 *   1 rear-center tape sensor (RC=W04).
 ****************************************************************************/

#ifndef SUB_PERIMETER_HSM_H
#define SUB_PERIMETER_HSM_H

#include <stdint.h>
#include "ES_Configure.h"
#include "ES_Events.h"

/**
 * @brief Initializes SubPerimeterHSM and transitions from InitPSubState.
 * @param resumeFollowing TRUE when resuming after a Slime Tower volley.
 */
uint8_t InitSubPerimeterHSM(uint8_t resumeFollowing);

/**
 * @brief Runs the event-driven SubPerimeterHSM state machine.
 */
ES_Event RunSubPerimeterHSM(ES_Event ThisEvent);

/**
 * @brief Proportional 3-front (FL, FC, FR) tape follower. Stops motors and
 *        returns TRUE when all front sensors leave tape or both flanks (FL+FR)
 *        are active simultaneously.
 */
uint8_t SubPerimeter_Steer(uint8_t tapeMask, int8_t speed);

/**
 * @brief Returns TRUE after sustained FC+RC alignment while following tape.
 */
uint8_t SubPerimeter_IsWallStable(void);

/**
 * @brief Returns TRUE when actively tracking perimeter tape in Perim_Follow
 *        (blocking false open-air triggers during seek/backoff/turns).
 */
uint8_t SubPerimeter_CanEngageBanner(void);

#endif /* SUB_PERIMETER_HSM_H */
