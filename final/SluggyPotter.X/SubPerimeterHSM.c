#include <stdint.h>

#include "ES_Configure.h"
#include "ES_Framework.h"
#include "BOARD.h"
#include "AD.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"
#include "SubPerimeterHSM.h"

#define CONTROL_MS              10U
#define WALL_LOCK_MS           300U
#define ALIGN_LOCK_MS           20U
#define SIDE_CORRECTION_MS     260U
#define SEARCH_SWEEP_MS        100U
#define OPEN_FLOOR_SEEK_MS      1800U
#define BACKUP_MS              130U
#define CORNER_TURN_MIN_MS     130U
#define CORNER_TURN_MAX_MS     360U
#define INWARD_TURN_MS         250U

#define SEEK_SPEED              65
#define FOLLOW_SPEED            63
#define REVERSE_SPEED          -48
#define TURN_SPEED              55
#define RECOVER_PIVOT_SPEED     50
#define CENTER_OFF_SLOWDOWN      6
#define FLANK_CORRECTION         4
#define CENTER_OFF_CORRECTION   10
#define FINE_TRIM_LIMIT          3
#define ADC_DEADBAND            36
#define ADC_PER_TRIM_STEP       36
#define FRONT_FLANKS (TAPE_FL_MASK | TAPE_FR_MASK)

typedef enum {
    Perim_SeekTape,
    Perim_FollowTape,
    Perim_Backup,
    Perim_TurnCW,
    Perim_RecoverTape,
    Perim_TurnInward,
} SubPerimeterHSMState_t;

static const char *StateNames[] = {
	"Perim_SeekTape",
	"Perim_FollowTape",
	"Perim_Backup",
	"Perim_TurnCW",
	"Perim_RecoverTape",
	"Perim_TurnInward",
};

static SubPerimeterHSMState_t CurrentState;
static uint32_t stateSince;
static uint32_t centerSince;
static uint32_t flankSince;
static uint8_t centerTracking;
static uint8_t correctionFlank;
static uint8_t lastFlank;
static uint8_t rearWasOnTape;

static int8_t FineTrim(void)
{
    int16_t left = Sluggy_ReadTapeSensor(TAPE_FL_AD_PIN);
    int16_t right = Sluggy_ReadTapeSensor(TAPE_FR_AD_PIN);
#if TAPE_DARK_IS_HIGH
    int16_t difference = right - left;
#else
    int16_t difference = left - right;
#endif
    if (difference >= -ADC_DEADBAND && difference <= ADC_DEADBAND) {
        return 0;
    }
    int16_t trim = difference / ADC_PER_TRIM_STEP;
    if (trim > FINE_TRIM_LIMIT) {
        return FINE_TRIM_LIMIT;
    }
    if (trim < -FINE_TRIM_LIMIT) {
        return -FINE_TRIM_LIMIT;
    }
    return (int8_t)trim;
}

uint8_t SubPerimeter_Steer(uint8_t tapeMask, int8_t speed)
{
    uint8_t front = tapeMask & TAPE_FRONT_MASK;
    uint8_t flank = front & FRONT_FLANKS;
    int8_t trim;

    if (!front || flank == FRONT_FLANKS) {
        Sluggy_StopMotors();
        return TRUE;
    }

    if (!flank) {
        trim = FineTrim();
    } else {
        trim = FLANK_CORRECTION;
        if (!(front & TAPE_FC_MASK)) {
            speed -= CENTER_OFF_SLOWDOWN;
            trim = CENTER_OFF_CORRECTION;
        }
        if (flank == TAPE_FL_MASK) {
            trim = -trim;
        }
    }

    Sluggy_Drive(speed + trim, speed - trim);
    return FALSE;
}

static void EnterState(SubPerimeterHSMState_t next, uint8_t mask, uint32_t now)
{
    CurrentState = next;
    stateSince = now;
    centerTracking = FALSE;
    correctionFlank = 0;

    switch (next) {
    case Perim_SeekTape:
        Sluggy_Drive(SEEK_SPEED, SEEK_SPEED);
        break;
    case Perim_FollowTape:
        SubPerimeter_Steer(mask, FOLLOW_SPEED);
        break;
    case Perim_Backup:
        rearWasOnTape = (mask & TAPE_RC_MASK) != 0;
        Sluggy_Drive(REVERSE_SPEED, REVERSE_SPEED);
        break;
    case Perim_TurnCW:
    case Perim_TurnInward:
        Sluggy_Drive(TURN_SPEED, -TURN_SPEED);
        break;
    case Perim_RecoverTape: {
        // Pivot in place when the forward edge sensors lose the line.
        int8_t turn = lastFlank == TAPE_FL_MASK ? -RECOVER_PIVOT_SPEED : RECOVER_PIVOT_SPEED;
        Sluggy_Drive(turn, -turn);
        break;
    }
    }
}

static void TrackCenter(uint8_t centered, uint32_t now)
{
    if (centered && !centerTracking) {
        centerSince = now;
    }
    centerTracking = centered;
}

static void UpdateNavigation(uint8_t mask, uint32_t now)
{
    uint8_t front = mask & TAPE_FRONT_MASK;
    uint8_t flank = front & FRONT_FLANKS;
    uint8_t rear = (mask & TAPE_RC_MASK) != 0;
    uint8_t centeredFront = front == TAPE_FC_MASK;
    uint32_t elapsed = now - stateSince;

    switch (CurrentState) {
    case Perim_SeekTape:
        if (front) {
            EnterState(Perim_Backup, mask, now);
        } else if (elapsed >= OPEN_FLOOR_SEEK_MS) {
            // Change heading if the straight search never found the line.
            EnterState(Perim_TurnInward, mask, now);
        }
        break;
    case Perim_FollowTape:
        if (!front) {
            EnterState(Perim_RecoverTape, mask, now);
            break;
        }
        if (flank == FRONT_FLANKS) {
            EnterState(Perim_Backup, mask, now);
            break;
        }
        TrackCenter(centeredFront && rear, now);
        if (flank != correctionFlank) {
            correctionFlank = flank;
            flankSince = now;
        }
        if (flank) {
            lastFlank = flank;
            if (now - flankSince >= SIDE_CORRECTION_MS) {
                EnterState(Perim_Backup, mask, now);
                break;
            }
        } else {
            lastFlank = 0;
        }
        SubPerimeter_Steer(mask, FOLLOW_SPEED);
        break;
    case Perim_Backup:
        // A fresh rear hit means reverse travel has reached black tape.
        if (elapsed >= BACKUP_MS || (rear && !rearWasOnTape)) {
            EnterState(Perim_TurnCW, mask, now);
        } else {
            rearWasOnTape = rear;
        }
        break;
    case Perim_TurnCW:
        TrackCenter(centeredFront, now);
        if (elapsed >= CORNER_TURN_MIN_MS &&
            centerTracking && now - centerSince >= ALIGN_LOCK_MS) {
            EnterState(Perim_FollowTape, mask, now);
        } else if (elapsed >= CORNER_TURN_MAX_MS && !centeredFront) {
            // No clean line after the corner. Turn toward the arena interior.
            EnterState(Perim_TurnInward, mask, now);
        }
        break;
    case Perim_RecoverTape:
        if (flank == FRONT_FLANKS) {
            EnterState(Perim_Backup, mask, now);
        } else if (front) {
            EnterState(Perim_FollowTape, mask, now);
        } else if (elapsed >= SEARCH_SWEEP_MS) {
            EnterState(Perim_TurnInward, mask, now);
        }
        break;
    case Perim_TurnInward:
        // The rear may still be swinging into place when the front finds the line.
        TrackCenter(centeredFront, now);
        if (centerTracking && now - centerSince >= ALIGN_LOCK_MS) {
            EnterState(Perim_FollowTape, mask, now);
        } else if (elapsed >= INWARD_TURN_MS && !centeredFront) {
            EnterState(front ? Perim_Backup : Perim_SeekTape, mask, now);
        }
        break;
    }
}

uint8_t SubPerimeter_IsWallStable(void)
{
    return CurrentState == Perim_FollowTape && centerTracking &&
           ((Sluggy_GetCachedTapeMask() & TAPE_ENABLED_MASK) ==
            (TAPE_FC_MASK | TAPE_RC_MASK)) &&
           ES_Timer_GetTime() - centerSince >= WALL_LOCK_MS;
}

uint8_t InitSubPerimeterHSM(uint8_t resumeFollowing)
{
    uint8_t mask = Sluggy_GetCachedTapeMask();
    uint8_t front = mask & TAPE_FRONT_MASK;
    uint32_t now = ES_Timer_GetTime();

    lastFlank = 0;
    BannerChecker_ResetTowerLatch();
    if ((mask & TAPE_ENABLED_MASK) == (TAPE_FC_MASK | TAPE_RC_MASK) ||
        (resumeFollowing && front && (front & FRONT_FLANKS) != FRONT_FLANKS)) {
        EnterState(Perim_FollowTape, mask, now);
    } else if (front) {
        EnterState(Perim_Backup, mask, now);
    } else if (mask & TAPE_RC_MASK) {
        EnterState(Perim_RecoverTape, mask, now);
    } else {
        EnterState(Perim_SeekTape, mask, now);
    }
    return ES_Timer_InitTimer(PERIM_STEER_TIMER, CONTROL_MS) == ES_Timer_OK;
}

ES_Event RunSubPerimeterHSM(ES_Event ThisEvent)
{
    ES_Tattle();
    if (ThisEvent.EventType == ES_EXIT) {
        ES_Timer_StopTimer(PERIM_STEER_TIMER);
    } else if (ThisEvent.EventType == ES_TIMEOUT && ThisEvent.EventParam == PERIM_STEER_TIMER) {
        UpdateNavigation(Sluggy_GetCachedTapeMask(), ES_Timer_GetTime());
        ES_Timer_InitTimer(PERIM_STEER_TIMER, CONTROL_MS);
        ThisEvent.EventType = ES_NO_EVENT;
    }
    ES_Tail();
    return ThisEvent;
}
