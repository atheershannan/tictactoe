/*
 * leds - colour policy (PDR 2, FR-2 to FR-7), brightness limit (25 %)
 * and mapping from board squares to positions in the LED chain.
 * Pure logic: no hardware calls, unit-tested on the PC.
 */
#ifndef LEDS_H
#define LEDS_H
#include <stdint.h>
#include "game_fsm.h"
#include "ws2812_spi.h"

#define LEDS_BRIGHTNESS_PCT 25    /* power budget, PDR 4 */
#define LEDS_DIM_PCT        25    /* pending move, relative to full colour */
#define LEDS_FLASH_MS       250   /* red and win flashing: on/off period */

/* Fills squares[0..8] with the colour of each square at time 'now' (ms). */
void leds_render(const fsm_t *f, uint32_t now, rgb_t squares[9]);

/* Places the 9 square colours into the chain. Returns the chain length to send. */
int leds_to_chain(const rgb_t squares[9], rgb_t chain[WS_MAX_LEDS]);
#endif
