#include <stdio.h>
#include <signal.h>
#include "scanner.h"
#include "board_io.h"
#include "debounce.h"
#include "evq.h"
#include "rt.h"
#include "timeutil.h"

#define SCAN_PRIORITY 80

static volatile sig_atomic_t running;

static void push_change(uint16_t inputs, const struct timespec *first_seen)
{
    event_t ev = { .inputs = inputs, .t_detect = *first_seen };
    evq_push(&ev);
}

static void *scanner_thread(void *arg)
{
    debounce_t db;
    struct timespec next = ts_now(), first_seen = next;
    uint16_t last_raw;

    (void)arg;
    last_raw = bio_read();
    debounce_init(&db, last_raw);
    push_change(last_raw, &next);          /* tell the logic the initial board */

    while (running) {
        ts_add_ms(&next, SCAN_PERIOD_MS);
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next, NULL);

        uint16_t raw = bio_read();
        if (raw != last_raw) {             /* remember when the change began */
            first_seen = ts_now();
            last_raw = raw;
        }
        if (debounce_update(&db, raw))
            push_change(db.stable, &first_seen);
    }
    return NULL;
}

int scanner_start(pthread_t *thread)
{
    running = 1;
    return rt_thread_create(thread, SCAN_PRIORITY, scanner_thread, NULL);
}

void scanner_stop(void)
{
    running = 0;
}
