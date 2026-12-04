/****************************************************************************
 * File:   SubPerimeterHSM.h
 * Description:
 *   Sub-HSM for four-sensor Clockwise (CW) perimeter tape following and center
 *   '+' cross recovery. FC and RC track the tape centerline, keeping the
 *   left-facing shooter toward the towers during clockwise travel.
 ****************************************************************************/

#ifndef SUB_PERIMETER_HSM_H
#define SUB_PERIMETER_HSM_H

#include <stdint.h>
#include "ES_Configure.h"
#include "ES_Events.h"

/* Drives along the centerline. Returns TRUE when the front spans a corner. */
uint8_t SubPerimeter_Steer(uint8_t tapeMask, int8_t speed);
uint8_t InitSubPerimeterHSM(void);
ES_Event RunSubPerimeterHSM(ES_Event ThisEvent);

/**
 * @brief Returns TRUE once Perim_FollowTapeCW has stably tracked perimeter
 *        tape for at least WALL_STABLE_MS (suppresses spurious triggers while
 *        still turning onto the boundary).
 */
uint8_t SubPerimeter_IsWallStable(void);

#endif /* SUB_PERIMETER_HSM_H */
