/*
 * scanner - real-time thread (SCHED_FIFO 80) that reads the inputs every
 * 10 ms, debounces them and pushes every accepted change to evq (PDR 5).
 */
#ifndef SCANNER_H
#define SCANNER_H
#include <pthread.h>

#define SCAN_PERIOD_MS 10

/* Starts the scan thread. Returns 0 or -1. */
int scanner_start(pthread_t *thread);

/* Asks the scan thread to finish; join it afterwards. */
void scanner_stop(void);
#endif
