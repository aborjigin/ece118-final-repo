/****************************************************************************
 * File:   SluggyHSM.h
 * Description:
 *   Top-level Hierarchical State Machine (Service 2) for Sluggy Potter and
 *   the Philosopher's Slime.
 ****************************************************************************/

#ifndef SLUGGY_HSM_H
#define SLUGGY_HSM_H

#include "ES_Configure.h"
#include "ES_Events.h"

/**
 * @brief Initializes SluggyHSM and posts ES_INIT to its queue.
 */
uint8_t InitSluggyHSM(uint8_t Priority);

/**
 * @brief Posts an event to SluggyHSM's queue.
 */
uint8_t PostSluggyHSM(ES_Event ThisEvent);

/**
 * @brief Runs the top-level Sluggy Potter HSM and its active Sub-HSMs.
 */
ES_Event RunSluggyHSM(ES_Event ThisEvent);

#endif /* SLUGGY_HSM_H */
