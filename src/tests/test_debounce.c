/* Debounce unit test (PDR 5: 3 identical readings), run on the PC (VM). */
#include <stdio.h>
#include "../debounce.h"

static int fails;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); fails++; } else printf("ok:   %s\n", msg); } while (0)

int main(void)
{
    debounce_t d;

    debounce_init(&d, 0);
    CHECK(!debounce_update(&d, 1) && !debounce_update(&d, 1), "2 readings: not yet");
    CHECK(debounce_update(&d, 1) && d.stable == 1, "3rd identical reading: accepted");
    CHECK(!debounce_update(&d, 1), "no change: no event");

    debounce_init(&d, 0);
    debounce_update(&d, 1); debounce_update(&d, 0); debounce_update(&d, 1);
    debounce_update(&d, 0); debounce_update(&d, 1);
    CHECK(d.stable == 0, "bouncing input is ignored");

    printf("\n%s (%d failed)\n", fails ? "Debounce FAILED" : "Debounce PASSED", fails);
    return fails ? 1 : 0;
}
