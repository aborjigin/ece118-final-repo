/****************************************************************************
 * File:   SubPerimeterHSM.h
 * Description:
 *   Sub-HSM for 4-sensor Clockwise (CW) perimeter tape following and center
 *   '+' cross rejection. Keeps the left-facing shooter & V-8 banner sensor
 *   aimed squarely outward toward the Slime Towers while preventing out-of-
 *   bounds disqualification via the FL=White / FR=Black overhang guard.
 ****************************************************************************/

#ifndef SUB_PERIMETER_HSM_H
#define SUB_PERIMETER_HSM_H

#include <stdint.h>
#include "ES_Configure.h"
#include "ES_Events.h"

uint8_t InitSubPerimeterHSM(void);
ES_Event RunSubPerimeterHSM(ES_Event ThisEvent);

/**
 * @brief Returns TRUE once Perim_FollowTapeCW has stably tracked perimeter
 *        tape for at least WALL_STABLE_MS (suppresses spurious triggers while
 *        still turning onto the boundary).
 */
uint8_t SubPerimeter_IsWallStable(void);

/**
 * @brief Hints to the next InitSubPerimeterHSM() that control is returning from
 *        wall-adjacent SubTowerHSM (not from the open arena interior), and whether
 *        FL was already outside the perimeter tape.
 */
void SubPerimeter_NotifyFromWall(uint8_t wasOutsideTape);

/**
 * @brief Resets persistent outer-perimeter confirmation state at the start
 *        of a match (preserved across EngageTower / Avoidance re-entries).
 */
void SubPerimeter_ResetMatch(void);

#endif /* SUB_PERIMETER_HSM_H */
