/* P12.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 7u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static void random_rows(uint32_t *row, uint8_t n, uint32_t pct)
{
    for (uint8_t i = 0; i < n; i++) row[i] = 0;
    for (uint8_t i = 0; i < n; i++) for (uint8_t j = (uint8_t)(i + 1u); j < n; j++)
        if (rnd() % 100u < pct) { row[i] |= 1u << j; row[j] |= 1u << i; }
}
int main(void)
{
    uint32_t row[32] = { 0 }; uint8_t k;
    row[0] = 0x6u; row[1] = 0x5u; row[2] = 0xBu; row[3] = 0x4u;
    CHECK(busiest(row, 4, &k) == 2u && k == 3u);
    for (int t = 0; t < 2000; t++) {
        uint8_t n = (uint8_t)(1u + rnd() % 32u);
        random_rows(row, n, rnd() % 60u);
        uint8_t bv = 0, bk = 0;
        for (uint8_t i = 0; i < n; i++) { uint8_t c = 0; for (uint8_t j = 0; j < 32; j++) c = (uint8_t)(c + ((row[i] >> j) & 1u)); if (c > bk) { bk = c; bv = i; } }
        CHECK(busiest(row, n, &k) == bv && k == bk);
    }
    return check_report("P12.01");
}
