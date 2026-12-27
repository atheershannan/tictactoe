/*
 * debounce - accepts an input change after 3 identical consecutive readings
 * (20-30 ms at a 10 ms scan period, PDR 5). Pure logic, unit-tested on the PC.
 */
#ifndef DEBOUNCE_H
#define DEBOUNCE_H
#include <stdbool.h>
#include <stdint.h>

#define DEBOUNCE_COUNT 3

typedef struct {
    uint16_t stable;      /* last accepted value */
    uint16_t candidate;   /* value being counted */
    int      count;       /* identical readings of candidate so far */
} debounce_t;

/* Starts with 'initial' as the accepted value. */
void debounce_init(debounce_t *d, uint16_t initial);

/* Feeds one raw reading. Returns true when the accepted value changed. */
bool debounce_update(debounce_t *d, uint16_t raw);
#endif
