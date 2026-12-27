/* rt - creating threads with SCHED_FIFO priorities (PDR 5). */
#ifndef RT_H
#define RT_H
#include <pthread.h>

/* Creates a SCHED_FIFO thread with 'priority'. If real-time scheduling is not
 * allowed, falls back to a normal thread and prints a warning. Returns 0 or -1. */
int rt_thread_create(pthread_t *t, int priority, void *(*fn)(void *), void *arg);
#endif
