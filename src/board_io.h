/*
 * board_io - reads the 9 reed switches and the 2 buttons (libgpiod v1).
 *
 * Pin map (PDR 4): squares 1-9 on GPIO 4, 5, 6, 12, 13, 16, 17, 22, 27,
 * HINT on GPIO 23, NEW GAME on GPIO 24. All inputs use the internal pull-up,
 * so a closed switch reads LOW.
 */
#ifndef BOARD_IO_H
#define BOARD_IO_H
#include <stdint.h>

#define BIO_NUM_INPUTS   11
#define BIO_SQUARES_MASK 0x1FFu      /* bits 0-8 */
#define BIO_HINT_BIT     (1u << 9)
#define BIO_NEWGAME_BIT  (1u << 10)

/* Opens /dev/gpiochip0 and requests the 11 input lines. Returns 0 or -1. */
int bio_open(void);

/* Returns the input mask: bit set = switch closed (piece present / button pressed). */
uint16_t bio_read(void);

/* Releases the lines and closes the chip. */
void bio_close(void);
#endif
