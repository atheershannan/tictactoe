#include <stdbool.h>
#include <string.h>
#include "leds.h"

/* LEDs under each square, as positions in the chain (0 = first LED after the
 * input end). Measured on the board on Dec 30, 2026; some squares have two LEDs.
 * -1 = no second LED. The strip is not cut: LEDs between squares stay off. */
#define LEDS_PER_SQUARE 2
static const int SQUARE_LEDS[9][LEDS_PER_SQUARE] = {
    { 45, -1 }, { 42, -1 }, { 40, -1 },   /* top row:    LED 46 | 43    | 41    */
    { 26, 27 }, { 23, 24 }, { 20, 21 },   /* middle row: 27-28  | 24-25 | 21-22 */
    {  7, -1 }, {  4,  5 }, {  1,  2 },   /* bottom row: LED 8  | 5-6   | 2-3   */
};

static const rgb_t OFF    = {   0,   0,   0 };
static const rgb_t BLUE   = {   0,   0, 255 };   /* X */
static const rgb_t YELLOW = { 255, 180,   0 };   /* O */
static const rgb_t RED    = { 255,   0,   0 };   /* error */
static const rgb_t GREEN  = {   0, 255,   0 };   /* hint */
static const rgb_t WHITE  = { 255, 255, 255 };   /* draw */

static rgb_t player_colour(cell_t p)
{
    return p == X ? BLUE : p == O ? YELLOW : OFF;
}

static rgb_t scale(rgb_t c, int pct)
{
    rgb_t s = { (uint8_t)(c.r * pct / 100), (uint8_t)(c.g * pct / 100), (uint8_t)(c.b * pct / 100) };
    return s;
}

static bool flash_on(uint32_t now)
{
    return (now / LEDS_FLASH_MS) % 2 == 0;
}

/* FR-3: confirmed pieces in full colour */
static void draw_confirmed(const fsm_t *f, rgb_t sq[9])
{
    for (int i = 0; i < 9; i++)
        sq[i] = player_colour(f->board.c[i]);
}

/* FR-2: the pending piece, dim, in the colour of the player to move */
static void draw_pending(const fsm_t *f, rgb_t sq[9])
{
    if (f->state == ST_PENDING && f->pending >= 0)
        sq[f->pending] = scale(player_colour(f->board.turn), LEDS_DIM_PCT);
}

/* FR-5: affected squares flash red */
static void draw_error(const fsm_t *f, uint32_t now, rgb_t sq[9])
{
    if (f->state != ST_ERROR)
        return;
    for (int i = 0; i < 9; i++)
        if (f->error_mask & (1u << i))
            sq[i] = flash_on(now) ? RED : OFF;
}

/* FR-6: hint square in green */
static void draw_hint(const fsm_t *f, rgb_t sq[9])
{
    if (f->hint >= 0 && f->state != ST_GAMEOVER)
        sq[f->hint] = GREEN;
}

/* FR-7: winning line flashes, a draw lights everything white */
static void draw_result(const fsm_t *f, uint32_t now, rgb_t sq[9])
{
    if (f->state != ST_GAMEOVER)
        return;
    if (f->winner == EMPTY) {
        for (int i = 0; i < 9; i++)
            sq[i] = WHITE;
        return;
    }
    for (int k = 0; k < 3; k++)
        sq[f->win_line[k]] = flash_on(now) ? player_colour(f->winner) : OFF;
}

static void limit_brightness(rgb_t sq[9])
{
    for (int i = 0; i < 9; i++)
        sq[i] = scale(sq[i], LEDS_BRIGHTNESS_PCT);
}

void leds_render(const fsm_t *f, uint32_t now, rgb_t squares[9])
{
    draw_confirmed(f, squares);
    draw_pending(f, squares);
    draw_error(f, now, squares);
    draw_hint(f, squares);
    draw_result(f, now, squares);
    limit_brightness(squares);
}

int leds_to_chain(const rgb_t squares[9], rgb_t chain[WS_MAX_LEDS])
{
    int len = 0;

    memset(chain, 0, sizeof(rgb_t) * WS_MAX_LEDS);
    for (int i = 0; i < 9; i++) {
        for (int k = 0; k < LEDS_PER_SQUARE; k++) {
            int pos = SQUARE_LEDS[i][k];
            if (pos < 0 || pos >= WS_MAX_LEDS)
                continue;
            chain[pos] = squares[i];
            if (pos + 1 > len)
                len = pos + 1;
        }
    }
    return len;
}
