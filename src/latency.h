/*
 * latency - response time from detected change to the end of the LED write
 * (NFR-1, NFR-4). Called from the logic thread only.
 */
#ifndef LATENCY_H
#define LATENCY_H
#include <time.h>

#define LAT_REPORT_EVERY 20   /* also report while running */

/* Records the time from t_detect until now. */
void lat_record(const struct timespec *t_detect);

/* Logs count, min, average and max in ms to syslog. */
void lat_report(void);
#endif
