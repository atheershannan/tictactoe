/*
 * game - the logic thread (SCHED_FIFO 60): takes input events, runs the
 * move state machine, renders the LEDs and records response times.
 */
#ifndef GAME_H
#define GAME_H
#include <pthread.h>

/* Starts the logic thread. Returns 0 or -1. */
int game_start(pthread_t *thread);

/* Asks the logic thread to finish; join it afterwards. */
void game_stop(void);
#endif
