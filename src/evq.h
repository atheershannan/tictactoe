/*
 * evq - bounded event queue between the scan thread and the logic thread.
 * Protected by a mutex and a condition variable (PDR 5).
 */
#ifndef EVQ_H
#define EVQ_H
#include <stdint.h>
#include <time.h>

#define EVQ_SIZE 16

typedef struct {
    uint16_t inputs;            /* debounced input mask (board_io bit layout) */
    struct timespec t_detect;   /* when the change was first seen */
} event_t;

/* Initialises the queue. Returns 0 or -1. */
int evq_init(void);

/* Adds an event. If the queue is full the oldest event is dropped. */
void evq_push(const event_t *ev);

/* Waits up to timeout_ms for an event. Returns 1 with *ev filled, 0 on timeout. */
int evq_pop(event_t *ev, int timeout_ms);

/* Frees the queue's mutex and condition variable. */
void evq_destroy(void);
#endif
