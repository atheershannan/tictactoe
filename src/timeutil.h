/* timeutil - small helpers around CLOCK_MONOTONIC. */
#ifndef TIMEUTIL_H
#define TIMEUTIL_H
#include <stdint.h>
#include <time.h>

static inline struct timespec ts_now(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t;
}

/* Milliseconds since an arbitrary start (wraps after 49 days). */
static inline uint32_t ms_now(void)
{
    struct timespec t = ts_now();
    return (uint32_t)(t.tv_sec * 1000 + t.tv_nsec / 1000000);
}

/* b - a in microseconds. */
static inline long us_between(const struct timespec *a, const struct timespec *b)
{
    return (b->tv_sec - a->tv_sec) * 1000000L + (b->tv_nsec - a->tv_nsec) / 1000;
}

/* Adds ms milliseconds to t. */
static inline void ts_add_ms(struct timespec *t, long ms)
{
    t->tv_nsec += ms * 1000000L;
    while (t->tv_nsec >= 1000000000L) {
        t->tv_nsec -= 1000000000L;
        t->tv_sec++;
    }
}
#endif
