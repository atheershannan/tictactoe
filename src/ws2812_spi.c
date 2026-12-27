#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include "ws2812_spi.h"

#define LEAD_BYTES  1
#define RESET_BYTES 100
#define FRAME_MAX   (LEAD_BYTES + WS_MAX_LEDS * WS_BYTES_PER_LED + RESET_BYTES)

#define PATTERN_ONE  0x6    /* 110 */
#define PATTERN_ZERO 0x4    /* 100 */

static int fd = -1;
static uint32_t speed_hz;

static int configure(uint32_t hz)
{
    uint8_t mode = SPI_MODE_0, bits = 8;

    if (ioctl(fd, SPI_IOC_WR_MODE, &mode) < 0 ||
        ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits) < 0 ||
        ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &hz) < 0) {
        perror("spi setup");
        return -1;
    }
    speed_hz = hz;
    return 0;
}

int ws_open(const char *dev, uint32_t hz)
{
    fd = open(dev, O_RDWR);
    if (fd < 0) {
        perror(dev);
        return -1;
    }
    if (configure(hz) < 0) {
        ws_close();
        return -1;
    }
    return 0;
}

/* Appends the 3 SPI bits for one LED data bit at bit position *pos. */
static void put_bit(uint8_t *out, int *pos, int bit)
{
    uint8_t pattern = bit ? PATTERN_ONE : PATTERN_ZERO;

    for (int k = 2; k >= 0; k--) {
        if (pattern & (1u << k))
            out[*pos / 8] |= 0x80 >> (*pos % 8);
        (*pos)++;
    }
}

static void put_byte(uint8_t *out, int *pos, uint8_t value)
{
    for (int b = 7; b >= 0; b--)
        put_bit(out, pos, value & (1u << b));
}

int ws_encode(const rgb_t *px, int n, uint8_t *out)
{
    int pos = 0;

    memset(out, 0, (size_t)n * WS_BYTES_PER_LED);
    for (int i = 0; i < n; i++) {
        put_byte(out, &pos, px[i].g);     /* GRB order */
        put_byte(out, &pos, px[i].r);
        put_byte(out, &pos, px[i].b);
    }
    return n * WS_BYTES_PER_LED;
}

int ws_show(const rgb_t *px, int n)
{
    static uint8_t frame[FRAME_MAX];
    struct spi_ioc_transfer t;
    int len;

    if (n > WS_MAX_LEDS)
        n = WS_MAX_LEDS;
    memset(frame, 0, sizeof frame);
    len = LEAD_BYTES + ws_encode(px, n, frame + LEAD_BYTES) + RESET_BYTES;

    memset(&t, 0, sizeof t);
    t.tx_buf = (unsigned long)frame;
    t.len = (uint32_t)len;
    t.speed_hz = speed_hz;
    t.bits_per_word = 8;
    if (ioctl(fd, SPI_IOC_MESSAGE(1), &t) < 0) {
        perror("SPI_IOC_MESSAGE");
        return -1;
    }
    return 0;
}

void ws_close(void)
{
    if (fd >= 0) {
        close(fd);
        fd = -1;
    }
}
