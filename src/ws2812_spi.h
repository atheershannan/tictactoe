/*
 * ws2812_spi - drives a WS2812B chain through /dev/spidev (PDR 5).
 *
 * Each LED data bit is sent as 3 SPI bits at 2.4 MHz: 110 for a 1, 100 for a 0.
 * Colours go out in GRB order. A frame starts with one zero byte and ends with
 * 100 zero bytes (about 330 us LOW) so the LEDs latch.
 */
#ifndef WS2812_SPI_H
#define WS2812_SPI_H
#include <stdint.h>

#define WS_SPI_HZ        2400000u
#define WS_MAX_LEDS      64          /* longest chain the driver accepts */
#define WS_BYTES_PER_LED 9           /* 24 bits x 3 SPI bits / 8 */

typedef struct { uint8_t r, g, b; } rgb_t;

/* Opens the SPI device (e.g. "/dev/spidev0.0") at 'hz'. Returns 0 or -1. */
int ws_open(const char *dev, uint32_t hz);

/* Encodes n LEDs into 'out' (n * WS_BYTES_PER_LED bytes). Returns the byte count. */
int ws_encode(const rgb_t *px, int n, uint8_t *out);

/* Sends n LEDs as one SPI transfer. Returns 0 or -1. */
int ws_show(const rgb_t *px, int n);

/* Closes the SPI device. */
void ws_close(void);
#endif
