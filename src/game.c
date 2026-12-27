#include <signal.h>
#include <string.h>
#include "game.h"
#include "game_fsm.h"
#include "evq.h"
#include "leds.h"
#include "latency.h"
#include "rt.h"
#include "timeutil.h"
#include "ws2812_spi.h"

#define LOGIC_PRIORITY   60
#define LOGIC_TIMEOUT_MS 50     /* drives the 1 s confirmation and the flashing */

static volatile sig_atomic_t running;

/* Renders the board and writes the LEDs if anything changed (or if forced). */
static void update_leds(const fsm_t *f, uint32_t now, int force)
{
    static rgb_t last[9];
    rgb_t squares[9], chain[WS_MAX_LEDS];

    leds_render(f, now, squares);
    if (!force && memcmp(squares, last, sizeof squares) == 0)
        return;
    memcpy(last, squares, sizeof last);
    ws_show(chain, leds_to_chain(squares, chain));
}

static void all_off(void)
{
    rgb_t chain[WS_MAX_LEDS] = { { 0, 0, 0 } };
    rgb_t squares[9] = { { 0, 0, 0 } };

    ws_show(chain, leds_to_chain(squares, chain));
}

static void *logic_thread(void *arg)
{
    fsm_t f;
    event_t ev;
    int first = 1;

    (void)arg;
    fsm_init(&f);
    all_off();

    while (running) {
        int got = evq_pop(&ev, LOGIC_TIMEOUT_MS);
        uint32_t now = ms_now();

        if (got)
            fsm_on_inputs(&f, ev.inputs, now);
        fsm_on_tick(&f, now);
        update_leds(&f, now, got);

        if (got && !first)                 /* the first event is the start-up board */
            lat_record(&ev.t_detect);
        first = 0;
    }
    all_off();
    return NULL;
}

int game_start(pthread_t *thread)
{
    running = 1;
    return rt_thread_create(thread, LOGIC_PRIORITY, logic_thread, NULL);
}

void game_stop(void)
{
    running = 0;
}
