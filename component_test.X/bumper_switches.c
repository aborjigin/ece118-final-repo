/*
 * Bumper switch test: prints a line each time a bumper is pressed or released.
 *
 * Wiring (Nov 24 plan): Omron V-156-1C25, COM -> GND, NO -> pin, 10k pull-up to 3.3 V,
 * so a pressed bumper reads 0.
 *   Front Right X-07, Front Left X-08, Rear Right X-09, Rear Left X-10
 * All four pins share LED bank 2, so pull the LED CONTROL jumper for bank 2 first.
 *
 * The Omron V datasheet gives no bounce time, and its 160 mA minimum load is far above the
 * 0.33 mA the pull-up passes, so the contacts can be noisy. Tune BUMP_DEBOUNCE_MS on the bot.
 */

#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include "IO_Ports.h"
#include "timers.h"

// a pin has to hold its new level this long before the change counts
#define BUMP_DEBOUNCE_MS 10

#define NUM_BUMPERS 4

static const char *const BumperNames[NUM_BUMPERS] = {
    "FRONT_RIGHT (X-07)", "FRONT_LEFT (X-08)", "REAR_RIGHT (X-09)", "REAR_LEFT (X-10)"
};

// bit i = bumper i in BumperNames order, 1 = pressed
static uint8_t ReadBumpers(void)
{
    uint8_t levels = PORTX07_BIT | (PORTX08_BIT << 1) | (PORTX09_BIT << 2) | (PORTX10_BIT << 3);

    return ~levels & 0x0F;
}

int main(void)
{
    uint8_t pressed; // debounced state, same bit layout as ReadBumpers()
    unsigned int disagreeSince[NUM_BUMPERS];
    unsigned int i;

    BOARD_Init();
    TIMERS_Init();
    PORTX07_TRIS = 1;
    PORTX08_TRIS = 1;
    PORTX09_TRIS = 1;
    PORTX10_TRIS = 1;

    pressed = ReadBumpers();
    printf("\r\nBumper switch test, debounce %u ms\r\n", BUMP_DEBOUNCE_MS);
    for (i = 0; i < NUM_BUMPERS; i++) {
        printf("  %s starts %s\r\n", BumperNames[i], (pressed & (1 << i)) ? "PRESSED" : "RELEASED");
        disagreeSince[i] = TIMERS_GetTime();
    }

    while (1) {
        uint8_t raw = ReadBumpers();
        unsigned int now = TIMERS_GetTime();

        for (i = 0; i < NUM_BUMPERS; i++) {
            uint8_t bit = 1 << i;

            if (!((raw ^ pressed) & bit)) {
                // pin agrees with the debounced state, so any bounce restarts the wait
                disagreeSince[i] = now;
            } else if (now - disagreeSince[i] >= BUMP_DEBOUNCE_MS) {
                pressed ^= bit;
                disagreeSince[i] = now;
                printf("[%u ms] %s %s  bumpers=0x%X\r\n", now, BumperNames[i],
                        (pressed & bit) ? "PRESSED" : "RELEASED", pressed);
            }
        }
    }
}
