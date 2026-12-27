#include <syslog.h>
#include <string.h>
#include "rt.h"

static int create_fifo(pthread_t *t, int priority, void *(*fn)(void *), void *arg)
{
    pthread_attr_t attr;
    struct sched_param sp = { .sched_priority = priority };
    int rc;

    pthread_attr_init(&attr);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    pthread_attr_setschedparam(&attr, &sp);
    rc = pthread_create(t, &attr, fn, arg);
    pthread_attr_destroy(&attr);
    return rc;
}

int rt_thread_create(pthread_t *t, int priority, void *(*fn)(void *), void *arg)
{
    int rc = create_fifo(t, priority, fn, arg);

    if (rc == 0)
        return 0;
    syslog(LOG_WARNING, "SCHED_FIFO %d not allowed (%s), using normal scheduling",
           priority, strerror(rc));
    return pthread_create(t, NULL, fn, arg) == 0 ? 0 : -1;
}
