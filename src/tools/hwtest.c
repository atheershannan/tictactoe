/*
 * tictactoe-hwtest - hardware checks for the breadboard and the board.
 *   tictactoe-hwtest inputs   print the input mask on every change (T-5)
 *   tictactoe-hwtest leds     colour test on the first 9 LEDs (T-4)
 *   tictactoe-hwtest loop     SPI loopback: wire pin 19 (MOSI) to pin 21 (MISO)
 */
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include "board_io.h"
#include "ws2812_spi.h"

#define SPI_DEV  "/dev/spidev0.0"
#define NUM_TEST 9

static volatile sig_atomic_t stop;
static void on_signal(int s) { (void)s; stop = 1; }

/* ---------- inputs ---------- */

static void print_mask(uint16_t m)
{
    for (int i = 0; i < 9; i++)
        putchar(m & (1u << i) ? '#' : '.');
    printf(" | HINT %d  NEW %d\n", !!(m & BIO_HINT_BIT), !!(m & BIO_NEWGAME_BIT));
    fflush(stdout);
}

static int test_inputs(void)
{
    uint16_t last = 0xFFFF;

    if (bio_open() < 0)
        return 1;
    printf("inputs: squares 1-9 | buttons. Ctrl+C to quit.\n");
    while (!stop) {
        uint16_t m = bio_read();
        if (m != last) {
            print_mask(m);
            last = m;
        }
        usleep(10000);
    }
    bio_close();
    return 0;
}

/* ---------- leds ---------- */

static void show_one(int index, rgb_t colour)
{
    rgb_t px[NUM_TEST];

    memset(px, 0, sizeof px);
    px[index] = colour;
    ws_show(px, NUM_TEST);
}

static void chase(const char *name, rgb_t colour)
{
    printf("%s: one LED moving along LEDs 1-9\n", name);
    for (int i = 0; i < NUM_TEST && !stop; i++) {
        show_one(i, colour);
        usleep(300000);
    }
}

static void show_x_and_o(void)
{
    rgb_t px[NUM_TEST];

    printf("all 9: blue / yellow alternating, 3 s\n");
    for (int i = 0; i < NUM_TEST; i++)
        px[i] = (i % 2) ? (rgb_t){ 40, 30, 0 } : (rgb_t){ 0, 0, 40 };
    ws_show(px, NUM_TEST);
    sleep(3);
}

static int test_leds(void)
{
    rgb_t off[NUM_TEST];

    if (ws_open(SPI_DEV, WS_SPI_HZ) < 0)
        return 1;
    chase("red",   (rgb_t){ 40, 0, 0 });
    chase("green", (rgb_t){ 0, 40, 0 });
    chase("blue",  (rgb_t){ 0, 0, 40 });
    if (!stop)
        show_x_and_o();
    memset(off, 0, sizeof off);
    ws_show(off, NUM_TEST);
    printf("off\n");
    ws_close();
    return 0;
}

/* ---------- loop ---------- */

static void print_bytes(const char *label, const uint8_t *b, int n)
{
    printf("%s", label);
    for (int i = 0; i < n; i++)
        printf(" %02x", b[i]);
    printf("\n");
}

static int test_loopback(void)
{
    uint8_t tx[8] = { 0x55, 0xAA, 0x00, 0xFF, 0x12, 0x34, 0x56, 0x78 }, rx[8] = { 0 };
    struct spi_ioc_transfer t;
    int fd = open(SPI_DEV, O_RDWR);

    if (fd < 0) {
        perror(SPI_DEV);
        return 1;
    }
    memset(&t, 0, sizeof t);
    t.tx_buf = (unsigned long)tx;
    t.rx_buf = (unsigned long)rx;
    t.len = sizeof tx;
    t.speed_hz = 1000000;
    t.bits_per_word = 8;
    if (ioctl(fd, SPI_IOC_MESSAGE(1), &t) < 0)
        perror("SPI_IOC_MESSAGE");
    close(fd);

    print_bytes("tx:", tx, 8);
    print_bytes("rx:", rx, 8);
    printf("%s\n", memcmp(tx, rx, sizeof tx) == 0 ? "LOOPBACK OK" : "LOOPBACK FAIL");
    return 0;
}

/* ---------- main ---------- */

static int usage(const char *prog)
{
    fprintf(stderr, "usage: %s inputs | leds | loop\n", prog);
    return 2;
}

int main(int argc, char **argv)
{
    signal(SIGINT, on_signal);
    if (argc < 2)
        return usage(argv[0]);
    if (strcmp(argv[1], "inputs") == 0) return test_inputs();
    if (strcmp(argv[1], "leds") == 0)   return test_leds();
    if (strcmp(argv[1], "loop") == 0)   return test_loopback();
    return usage(argv[0]);
}
