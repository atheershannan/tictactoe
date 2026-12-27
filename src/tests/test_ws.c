/* T-3: WS2812B encoder unit test, run on the PC (VM). */
#include <stdio.h>
#include <string.h>
#include "../ws2812_spi.h"

static int fails;
#define CHECK(cond, msg) do { if (!(cond)) { printf("FAIL: %s\n", msg); fails++; } else printf("ok:   %s\n", msg); } while (0)

int main(void)
{
    uint8_t out[2 * WS_BYTES_PER_LED];

    /* GRB: g=0x00 -> 100 x8, r=0xFF -> 110 x8, b=0x80 -> 110 then 100 x7 */
    rgb_t one = { .r = 0xFF, .g = 0x00, .b = 0x80 };
    const uint8_t expected[9] = { 0x92, 0x49, 0x24,  0xDB, 0x6D, 0xB6,  0xD2, 0x49, 0x24 };
    int n = ws_encode(&one, 1, out);
    CHECK(n == 9, "one LED = 9 SPI bytes");
    CHECK(memcmp(out, expected, 9) == 0, "bit patterns and GRB order");

    rgb_t two[2] = { { 0, 0, 0 }, { 0, 0, 0 } };
    n = ws_encode(two, 2, out);
    CHECK(n == 18, "two LEDs = 18 SPI bytes");
    CHECK(out[9] == 0x92 && out[17] == 0x24, "second LED follows the first");

    printf("\n%s (%d failed)\n", fails ? "T-3 FAILED" : "T-3 PASSED", fails);
    return fails ? 1 : 0;
}
