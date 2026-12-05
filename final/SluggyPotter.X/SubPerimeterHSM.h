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

/* Drives along the centerline. Stops and returns TRUE for lost tape or a corner. */
uint8_t SubPerimeter_Steer(uint8_t tapeMask, int8_t speed);
/* Allow a robot already traveling along the line to resume using its front row. */
uint8_t InitSubPerimeterHSM(uint8_t resumeFollowing);
ES_Event RunSubPerimeterHSM(ES_Event ThisEvent);

/**
 * @brief Returns TRUE after a sustained lock on both center sensors.
 */
uint8_t SubPerimeter_IsWallStable(void);

#endif /* SUB_PERIMETER_HSM_H */
