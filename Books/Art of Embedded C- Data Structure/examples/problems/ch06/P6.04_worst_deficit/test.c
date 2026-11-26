/* P6.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 3u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t brute(const uint16_t *d, uint16_t n)
{
    uint32_t best = 0;
    for (uint16_t a = 0; a < n; a++) { uint16_t m = 0xFFFF; for (uint16_t b = a; b < n; b++) { if (d[b] < m) m = d[b]; uint32_t v = (uint32_t)m * (uint32_t)(b - a + 1u); if (v > best) best = v; } }
    return best;
}

int main(void)
{
    uint16_t st[1024], d[1024];
    const uint16_t e1[] = { 2, 1, 5, 6, 2, 3 }, e2[] = { 3, 3, 3 };
    CHECK(worst_deficit(e1, 6, st) == 10u);
    CHECK(worst_deficit(e2, 3, st) == 9u);
    CHECK(worst_deficit(e1, 0, st) == 0u);
    for (uint16_t i = 0; i < 1024; i++) d[i] = 1000u;
    CHECK(worst_deficit(d, 1024, st) == 1024000u);                          /* one long steady deficit */
    for (uint16_t i = 0; i < 1024; i++) d[i] = i;
    CHECK(worst_deficit(d, 1024, st) == 512u * 512u);                       /* rising: the best run is 512..1023 */
    for (int t = 0; t < 3000; t++) {
        uint16_t n = (uint16_t)(rnd() % 200u);
        for (uint16_t i = 0; i < n; i++) d[i] = (uint16_t)(rnd() % ((t % 3 == 0) ? 4u : 500u));
        CHECK(worst_deficit(d, n, st) == brute(d, n));
    }
    return check_report("P6.04");
}
