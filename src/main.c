/*
 * tictactoe - Smart Tic-Tac-Toe board (PDR).
 * main: initialisation, real-time setup, the two threads, clean shutdown.
 */
#include <signal.h>
#include <syslog.h>
#include <sys/mman.h>
#include "board_io.h"
#include "evq.h"
#include "game.h"
#include "latency.h"
#include "scanner.h"
#include "ws2812_spi.h"

#define SPI_DEV "/dev/spidev0.0"

static int open_hardware(void)
{
    if (bio_open() < 0)
        return -1;
    if (ws_open(SPI_DEV, WS_SPI_HZ) < 0) {
        bio_close();
        return -1;
    }
    return 0;
}

static void close_hardware(void)
{
    ws_close();
    bio_close();
}

/* Block SIGINT/SIGTERM in every thread; main waits for them with sigwait(). */
static void block_signals(sigset_t *set)
{
    sigemptyset(set);
    sigaddset(set, SIGINT);
    sigaddset(set, SIGTERM);
    pthread_sigmask(SIG_BLOCK, set, NULL);
}

static void lock_memory(void)
{
    if (mlockall(MCL_CURRENT | MCL_FUTURE) < 0)
        syslog(LOG_WARNING, "mlockall failed: %m");
}

int main(void)
{
    pthread_t scan_t, logic_t;
    sigset_t set;
    int sig;

    /* syslog (PDR / course guideline): messages go to /var/log/messages;
     * LOG_PERROR also prints them when started from a terminal. */
    openlog("tictactoe", LOG_PID | LOG_PERROR, LOG_USER);

    if (open_hardware() < 0 || evq_init() < 0) {
        syslog(LOG_ERR, "cannot open the hardware");
        return 1;
    }
    lock_memory();
    block_signals(&set);

    if (game_start(&logic_t) < 0 || scanner_start(&scan_t) < 0) {
        syslog(LOG_ERR, "cannot start threads");
        return 1;
    }
    syslog(LOG_INFO, "running (Ctrl+C or SIGTERM to stop)");

    sigwait(&set, &sig);                   /* sleep until Ctrl+C or kill */

    scanner_stop();
    pthread_join(scan_t, NULL);
    game_stop();
    pthread_join(logic_t, NULL);

    lat_report();
    evq_destroy();
    close_hardware();
    syslog(LOG_INFO, "stopped");
    closelog();
    return 0;
}
