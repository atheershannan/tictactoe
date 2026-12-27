#include <syslog.h>
#include "latency.h"
#include "timeutil.h"

static long count, min_us, max_us;
static long long sum_us;

void lat_record(const struct timespec *t_detect)
{
    struct timespec now = ts_now();
    long us = us_between(t_detect, &now);

    if (count == 0 || us < min_us) min_us = us;
    if (us > max_us) max_us = us;
    sum_us += us;
    count++;
    if (count % LAT_REPORT_EVERY == 0)
        lat_report();
}

void lat_report(void)
{
    if (count == 0) {
        syslog(LOG_INFO, "latency: no samples");
        return;
    }
    syslog(LOG_INFO, "latency: %ld samples, min %.1f ms, avg %.1f ms, max %.1f ms (limit 50 ms)",
           count, min_us / 1000.0, (double)sum_us / count / 1000.0, max_us / 1000.0);
}
