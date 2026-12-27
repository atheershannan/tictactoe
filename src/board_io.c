#include <stdio.h>
#include <gpiod.h>
#include "board_io.h"

#define CONSUMER "tictactoe"

/* Order = bit order of the mask: squares 1-9, HINT, NEW GAME */
static unsigned int offsets[BIO_NUM_INPUTS] = { 4, 5, 6, 12, 13, 16, 17, 22, 27, 23, 24 };

static struct gpiod_chip *chip;
static struct gpiod_line_bulk lines;

static int request_inputs(void)
{
    if (gpiod_chip_get_lines(chip, offsets, BIO_NUM_INPUTS, &lines) < 0) {
        perror("gpiod_chip_get_lines");
        return -1;
    }
    if (gpiod_line_request_bulk_input_flags(&lines, CONSUMER,
            GPIOD_LINE_REQUEST_FLAG_BIAS_PULL_UP) < 0) {
        perror("gpiod_line_request_bulk_input_flags");
        return -1;
    }
    return 0;
}

int bio_open(void)
{
    chip = gpiod_chip_open("/dev/gpiochip0");
    if (!chip) {
        perror("gpiod_chip_open /dev/gpiochip0");
        return -1;
    }
    if (request_inputs() < 0) {
        gpiod_chip_close(chip);
        chip = NULL;
        return -1;
    }
    return 0;
}

uint16_t bio_read(void)
{
    int values[BIO_NUM_INPUTS];
    uint16_t mask = 0;

    if (gpiod_line_get_value_bulk(&lines, values) < 0)
        return 0;
    for (int i = 0; i < BIO_NUM_INPUTS; i++)
        if (values[i] == 0)              /* LOW = closed */
            mask |= 1u << i;
    return mask;
}

void bio_close(void)
{
    if (!chip)
        return;
    gpiod_line_release_bulk(&lines);
    gpiod_chip_close(chip);
    chip = NULL;
}
