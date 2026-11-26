/* P13.02 — tests. Build and run:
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
int main(void)
{
    CHECK(longest_pass_us(64, 87, 3) == 5376u);
    CHECK(longest_pass_us(64, 87, 0) == 5568u);
    CHECK(longest_pass_us(16, 10, 10) == 0u);
    CHECK(longest_pass_us(16, 10, 20) == 0u);                 /* the interrupts alone take all the time */
    uint32_t parts[4] = { 1200, 900, 2800, 400 };
    CHECK(fits(parts, 4, 64, 87, 3) && !fits(parts, 4, 32, 87, 3));
    for (int t = 0; t < 5000; t++) {
        uint32_t n = 1u + rnd() % 512u, b = 1u + rnd() % 2000u, i = rnd() % 100u;
        uint64_t want = (uint64_t)n * b > (uint64_t)n * i ? (uint64_t)n * b - (uint64_t)n * i : 0u;
        CHECK(longest_pass_us(n, b, i) == (uint32_t)want);
        uint32_t ps[6]; uint64_t s = 0; size_t k = rnd() % 7u;
        for (size_t j = 0; j < k; j++) { ps[j] = rnd() % 200000u; s += ps[j]; }
        CHECK(fits(ps, k, n, b, i) == (s <= want));
    }
    return check_report("P13.02");
}
