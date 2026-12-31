/* LED colour policy tests (FR-2 to FR-7), run on the PC (VM). */
#include <stdio.h>
#include "../leds.h"

static int fails;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); fails++; } else printf("ok:   %s\n", msg); } while (0)

static int is(rgb_t c, int r, int g, int b) { return c.r == r && c.g == g && c.b == b; }

int main(void)
{
    fsm_t f;
    rgb_t sq[9];

    fsm_init(&f);
    fsm_on_inputs(&f, 1u << 0, 0);                 /* X places on square 1 */
    leds_render(&f, 0, sq);
    CHECK(is(sq[0], 0, 0, 15), "pending X: dim blue");
    CHECK(is(sq[1], 0, 0, 0), "empty square: off");

    fsm_on_tick(&f, 1000);                         /* confirmed */
    leds_render(&f, 1000, sq);
    CHECK(is(sq[0], 0, 0, 63), "confirmed X: full blue at 25 % limit");

    fsm_on_inputs(&f, 0, 1100);                    /* confirmed piece lifted */
    leds_render(&f, 1000, sq);
    CHECK(is(sq[0], 63, 0, 0), "error: red (on phase)");
    leds_render(&f, 1250, sq);
    CHECK(is(sq[0], 0, 0, 0), "error: off (off phase)");

    fsm_init(&f);
    f.hint = 4;
    leds_render(&f, 0, sq);
    CHECK(is(sq[4], 0, 63, 0), "hint: green");

    fsm_init(&f);
    f.state = ST_GAMEOVER; f.winner = EMPTY;
    leds_render(&f, 0, sq);
    CHECK(is(sq[0], 63, 63, 63) && is(sq[8], 63, 63, 63), "draw: all white");

    int max = 0;
    for (int i = 0; i < 9; i++) {
        if (sq[i].r > max) max = sq[i].r;
        if (sq[i].g > max) max = sq[i].g;
        if (sq[i].b > max) max = sq[i].b;
    }
    CHECK(max <= 255 * LEDS_BRIGHTNESS_PCT / 100, "brightness never above 25 %");

    rgb_t chain[WS_MAX_LEDS];
    CHECK(leds_to_chain(sq, chain) == 46, "board map: chain of 46 LEDs");

    printf("\n%s (%d failed)\n", fails ? "LED tests FAILED" : "LED tests PASSED", fails);
    return fails ? 1 : 0;
}
