/* P12.02 — tests. Build and run:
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
    uint32_t row[32] = { 0 };
    row[0] = 0x6u; row[1] = 0xDu; row[2] = 0xBu; row[3] = 0x6u;
    CHECK(triangles(row, 4) == 2u);
    for (int t = 0; t < 1000; t++) {
        uint8_t n = (uint8_t)(1u + rnd() % 32u);
        random_rows(row, n, rnd() % 70u);
        uint32_t want = 0;
        for (uint8_t a = 0; a < n; a++) for (uint8_t b = (uint8_t)(a + 1u); b < n; b++) for (uint8_t c = (uint8_t)(b + 1u); c < n; c++)
            if ((row[a] >> b & 1u) && (row[a] >> c & 1u) && (row[b] >> c & 1u)) want++;
        CHECK(triangles(row, n) == want);
    }
    for (uint8_t i = 0; i < 32; i++) row[i] = 0xFFFFFFFFu & ~(1u << i);
    CHECK(triangles(row, 32) == 4960u);                                    /* 32 choose 3 */
    return check_report("P12.02");
}
