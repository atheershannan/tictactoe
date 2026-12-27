#include "debounce.h"

void debounce_init(debounce_t *d, uint16_t initial)
{
    d->stable = initial;
    d->candidate = initial;
    d->count = DEBOUNCE_COUNT;
}

bool debounce_update(debounce_t *d, uint16_t raw)
{
    if (raw != d->candidate) {          /* a new value starts counting */
        d->candidate = raw;
        d->count = 1;
    } else if (d->count < DEBOUNCE_COUNT) {
        d->count++;
    }

    if (d->count == DEBOUNCE_COUNT && d->candidate != d->stable) {
        d->stable = d->candidate;
        return true;
    }
    return false;
}
