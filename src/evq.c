#include <pthread.h>
#include "evq.h"
#include "timeutil.h"

static event_t buf[EVQ_SIZE];
static int head, count;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t not_empty;

int evq_init(void)
{
    pthread_condattr_t attr;

    head = count = 0;
    if (pthread_condattr_init(&attr) != 0)
        return -1;
    pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);   /* timeouts on the same clock */
    int rc = pthread_cond_init(&not_empty, &attr);
    pthread_condattr_destroy(&attr);
    return rc == 0 ? 0 : -1;
}

void evq_push(const event_t *ev)
{
    pthread_mutex_lock(&lock);
    if (count == EVQ_SIZE) {              /* full: drop the oldest */
        head = (head + 1) % EVQ_SIZE;
        count--;
    }
    buf[(head + count) % EVQ_SIZE] = *ev;
    count++;
    pthread_cond_signal(&not_empty);
    pthread_mutex_unlock(&lock);
}

int evq_pop(event_t *ev, int timeout_ms)
{
    struct timespec deadline = ts_now();
    int got = 0;

    ts_add_ms(&deadline, timeout_ms);
    pthread_mutex_lock(&lock);
    while (count == 0) {
        if (pthread_cond_timedwait(&not_empty, &lock, &deadline) != 0)
            break;                        /* timeout */
    }
    if (count > 0) {
        *ev = buf[head];
        head = (head + 1) % EVQ_SIZE;
        count--;
        got = 1;
    }
    pthread_mutex_unlock(&lock);
    return got;
}

void evq_destroy(void)
{
    pthread_cond_destroy(&not_empty);
}
