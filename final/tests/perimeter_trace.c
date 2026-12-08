/* Event-driven trace & edge-case tests for SubPerimeterHSM (host-compiled).
 * Verify on any host C compiler or Python/XC32 build.
 */
#include <assert.h>
#include <stdio.h>
#include "SubPerimeterHSM.h"
#include "ES_Timers.h"
#include "AD.h"
#include "SluggyHardware.h"
#include "SluggyEventCheckers.h"

static uint32_t nowMs = 0;
static uint8_t  tapeMask = 0;
static uint8_t  stateTimerActive = 0;
static uint32_t stateTimerExpiry = 0;
static uint8_t  steerTimerActive = 0;
static uint32_t steerTimerExpiry = 0;
static uint16_t adcFL = 0;
static uint16_t adcFR = 0;
static int      leftCmd = 0;
static int      rightCmd = 0;

uint32_t ES_Timer_GetTime(void) { return nowMs; }
uint8_t Sluggy_GetCachedTapeMask(void) { return tapeMask; }
uint16_t Sluggy_ReadTapeSensor(uint16_t pin)
{
    if (pin == TAPE_FL_AD_PIN) {
        return adcFL;
    }
    if (pin == TAPE_FR_AD_PIN) {
        return adcFR;
    }
    return 0;
}
void BannerChecker_ResetTowerLatch(void) {}
void Sluggy_Drive(int8_t l, int8_t r) { leftCmd = l; rightCmd = r; }
void Sluggy_StopMotors(void) { Sluggy_Drive(0, 0); }

ES_TimerReturn_t ES_Timer_InitTimer(uint8_t timer, uint32_t delay)
{
    assert(delay > 0);
    if (timer == PERIM_STATE_TIMER) {
        stateTimerActive = 1;
        stateTimerExpiry = nowMs + delay;
        return ES_Timer_OK;
    }
    if (timer == PERIM_STEER_TIMER) {
        steerTimerActive = 1;
        steerTimerExpiry = nowMs + delay;
        return ES_Timer_OK;
    }
    assert(0 && "Unexpected timer in SubPerimeterHSM");
    return ES_Timer_ERR;
}

ES_TimerReturn_t ES_Timer_StopTimer(uint8_t timer)
{
    if (timer == PERIM_STATE_TIMER) {
        stateTimerActive = 0;
        return ES_Timer_OK;
    }
    if (timer == PERIM_STEER_TIMER) {
        steerTimerActive = 0;
        return ES_Timer_OK;
    }
    assert(0 && "Unexpected timer stop in SubPerimeterHSM");
    return ES_Timer_ERR;
}

static void startPerim(uint8_t initMask, uint8_t resume)
{
    stateTimerActive = 0;
    steerTimerActive = 0;
    adcFL = 0;
    adcFR = 0;
    tapeMask = initMask;
    assert(InitSubPerimeterHSM(resume));
}

static void postTape(uint8_t newMask)
{
    uint8_t newlyOn = newMask & (uint8_t)(~tapeMask);
    ES_Event ev;
    ev.EventType = (newlyOn != 0) ? TAPE_DETECTED : TAPE_CLEARED;
    ev.EventParam = newMask;
    tapeMask = newMask;
    assert(RunSubPerimeterHSM(ev).EventType == ES_NO_EVENT);
}

static void advanceMs(uint32_t ms)
{
    uint32_t i;
    for (i = 0; i < ms; i++) {
        nowMs++;
        if (stateTimerActive && nowMs >= stateTimerExpiry) {
            ES_Event ev = {ES_TIMEOUT, PERIM_STATE_TIMER};
            stateTimerActive = 0;
            assert(RunSubPerimeterHSM(ev).EventType == ES_NO_EVENT);
        }
        if (steerTimerActive && nowMs >= steerTimerExpiry) {
            ES_Event ev = {ES_TIMEOUT, PERIM_STEER_TIMER};
            steerTimerActive = 0;
            assert(RunSubPerimeterHSM(ev).EventType == ES_NO_EVENT);
        }
    }
}

static void testShallowAndWallLock(void)
{
    startPerim(0, 0);
    assert(leftCmd > 0 && leftCmd == rightCmd); /* Perim_Seek */
    assert(!SubPerimeter_CanEngageBanner());
    assert(!SubPerimeter_IsWallStable());

    /* FL hits first -> Perim_EntryAdvance (forward, NOT CCW into wall!) */
    postTape(TAPE_FL_MASK);
    assert(leftCmd > 0 && leftCmd == rightCmd);

    /* FL+FC (RC=0) -> Perim_EntryPivotCW (CW pivot until FC & FR clear) */
    postTape(TAPE_FL_MASK | TAPE_FC_MASK);
    assert(leftCmd > 0 && rightCmd < 0);
    advanceMs(45);
    postTape(TAPE_FL_MASK);
    advanceMs(20);
    /* Transitions to Perim_EntryStep (FL-only straight or left curve: 54, 60) */
    assert(leftCmd == 54 && rightCmd == 60);

    /* EntryStep lands FC (RC=0) -> 50 ms CW nibbleOnly (68, -68) -> Perim_Follow */
    postTape(TAPE_FC_MASK);
    assert(leftCmd == 68 && rightCmd == -68);
    advanceMs(50);
    assert(leftCmd > 0 && rightCmd > 0); /* Now in Perim_Follow */
    assert(SubPerimeter_CanEngageBanner());
    assert(!SubPerimeter_IsWallStable());

    /* Rear sensor engages FC+RC, then flank flicker FC+FR+RC preserves 210 ms wall lock */
    postTape(TAPE_FC_MASK | TAPE_RC_MASK);
    assert(!SubPerimeter_IsWallStable());
    advanceMs(110);
    postTape(TAPE_FC_MASK | TAPE_FR_MASK | TAPE_RC_MASK);
    assert(leftCmd > rightCmd); /* Steer CW */
    advanceMs(100);
    assert(SubPerimeter_IsWallStable());
}

static void testSteepAndObtuseEntry(void)
{
    /* FC-alone (RC=0) 85%-rear-axle entry -> Perim_BackOff (185 ms) -> Perim_EntryTurnCW */
    startPerim(0, 0);
    postTape(TAPE_FC_MASK);
    assert(leftCmd < 0 && leftCmd == rightCmd);
    advanceMs(185);
    assert(leftCmd > 0 && rightCmd < 0);

    /* Wide FL+FR entry -> Perim_BackOff -> early RC hit -> Perim_EntryTurnCW */
    startPerim(TAPE_FRONT_MASK, 0);
    assert(leftCmd < 0 && leftCmd == rightCmd);
    advanceMs(40);
    postTape(TAPE_RC_MASK); /* New rear hit cuts backup short! */
    assert(leftCmd > 0 && rightCmd < 0); /* CW turn */

    /* Stale PERIM_STATE_TIMER timeout must be ignored */
    ES_Event stale = {ES_TIMEOUT, PERIM_STATE_TIMER};
    assert(RunSubPerimeterHSM(stale).EventType == ES_NO_EVENT);
    assert(leftCmd > 0 && rightCmd < 0);

    /* FR-only obtuse entry -> Perim_BackOff (185 ms) -> Perim_EntryTurnCW */
    startPerim(0, 0);
    postTape(TAPE_FR_MASK);
    assert(leftCmd < 0 && leftCmd == rightCmd);
    advanceMs(185);
    assert(leftCmd > 0 && rightCmd < 0);
}

static void testFanGapBridge(void)
{
    /* Fan-sensor analog gap bridge while RC tracks tape (75 ms window) */
    startPerim(TAPE_FC_MASK | TAPE_RC_MASK, 0);
    adcFL = 100;
    adcFR = 200; /* FR darker (+100 > +35): pull CW (74, 42) */
    postTape(TAPE_RC_MASK);
    assert(leftCmd == 74 && rightCmd == 42);

    /* 25 ms trim refresh flips to FL darker -> pull left (42, 74) */
    adcFL = 220;
    adcFR = 100;
    advanceMs(25);
    assert(leftCmd == 42 && rightCmd == 74);

    /* Recovering FC within 75 ms cancels bridge without corner backoff */
    advanceMs(15);
    adcFL = 0;
    adcFR = 0;
    postTape(TAPE_FC_MASK | TAPE_RC_MASK);
    advanceMs(45);
    assert(leftCmd > 0 && rightCmd > 0);

    /* With neutral ADCs, lastFlank=FR pulls CW (74, 42) across fan gap */
    postTape(TAPE_FC_MASK | TAPE_FR_MASK | TAPE_RC_MASK);
    postTape(TAPE_FC_MASK | TAPE_RC_MASK);
    postTape(TAPE_RC_MASK);
    assert(leftCmd == 74 && rightCmd == 42);
}

static void testCornerAndCrossEscape(void)
{
    /* Outer 90-deg CW corner: Follow -> front=0 -> bridge 75ms (RC=1) -> backoff 100ms -> CornerTurnCW */
    startPerim(TAPE_FC_MASK | TAPE_RC_MASK, 0);
    postTape(TAPE_RC_MASK); /* front off tape while RC on tape */
    assert(leftCmd > 0 && rightCmd > 0); /* Bridging gap */
    advanceMs(75);
    assert(leftCmd < 0 && leftCmd == rightCmd); /* Corner backoff */
    advanceMs(100);
    assert(leftCmd > 0 && rightCmd < 0); /* CornerTurnCW */

    /* Perpendicular corner wall sweeps FL -> FC -> Follow after >=205 ms */
    advanceMs(100);
    postTape(TAPE_FL_MASK);
    advanceMs(110);
    postTape(TAPE_FL_MASK | TAPE_FC_MASK);
    assert(rightCmd > leftCmd && leftCmd > 0); /* Back in Perim_Follow */
    assert(SubPerimeter_CanEngageBanner());

    /* '+' cross dead-end: residual tape within 30 ms blanking clears, then pure white for 300 ms -> Perim_Seek */
    postTape(0); /* front=0, RC=0 -> 35 ms bridge + 100 ms backoff */
    advanceMs(35 + 100);
    assert(leftCmd > 0 && rightCmd < 0); /* CornerTurnCW */
    advanceMs(10);
    postTape(TAPE_FL_MASK); /* residual tape inside 30 ms blanking window */
    advanceMs(10);
    postTape(0); /* cleared at t = 20 ms before 30 ms blanking ends */
    advanceMs(280); /* reaches 300 ms CORNER_DEADEND_MS with sawCornerLeg=FALSE */
    assert(leftCmd == 74 && rightCmd == 74); /* Straight Perim_Seek */
    assert(!SubPerimeter_CanEngageBanner());
}

static void testResumeAndBubbling(void)
{
    /* Resume after tower when nose is slightly ahead of tape (front=0, RC=1) */
    startPerim(TAPE_RC_MASK, 1);
    assert(leftCmd > 0 && rightCmd > 0); /* Bridges 75 ms before 100 ms corner backoff */
    advanceMs(75 + 100);
    assert(leftCmd > 0 && rightCmd < 0);

    /* Unrelated events and timers must bubble up unmodified */
    ES_Event bump = {BUMP_PRESSED, BUMP_FL_MASK};
    assert(RunSubPerimeterHSM(bump).EventType == BUMP_PRESSED);
    ES_Event navTimeout = {ES_TIMEOUT, NAV_TIMER};
    ES_Event ret = RunSubPerimeterHSM(navTimeout);
    assert(ret.EventType == ES_TIMEOUT && ret.EventParam == NAV_TIMER);

    /* ES_EXIT stops both timers and bubbles ES_EXIT */
    assert(RunSubPerimeterHSM(EXIT_EVENT).EventType == ES_EXIT);
    assert(!stateTimerActive && !steerTimerActive);
}

int main(void)
{
    nowMs = 0xFFFFFF00u; /* Wraparound safety check */
    testShallowAndWallLock();
    testSteepAndObtuseEntry();
    testFanGapBridge();
    testCornerAndCrossEscape();
    testResumeAndBubbling();
    puts("All event-driven SubPerimeterHSM trace checks passed");
    return 0;
}
