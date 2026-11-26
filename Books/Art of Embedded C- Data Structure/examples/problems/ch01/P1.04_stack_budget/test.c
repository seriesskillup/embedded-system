/* P1.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 11u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t brute(const uint16_t *f, uint8_t v, const uint8_t *from, const uint8_t *to, int m)
{
    uint32_t best = 0;
    for (int k = 0; k < m; k++) if (from[k] == v) { uint32_t d = brute(f, to[k], from, to, m); if (d > best) best = d; }
    return f[v] + best;
}
int main(void)
{
    const uint16_t f[] = { 32, 16, 100, 40 }; const uint8_t fr[] = { 0, 1, 0 }, to[] = { 1, 3, 2 };
    CHECK(worst_stack(f, 4, fr, to, 3, 0) == 132u && worst_stack(f, 4, fr, to, 3, 64) == 196u);
    CHECK(worst_stack(f, 4, fr, to, 0, 8) == 40u);                            /* main alone */
    uint16_t fs[64]; uint8_t a[400], b[400];
    for (int t = 0; t < 500; t++) {
        uint8_t n = (uint8_t)(1u + rnd() % 30u); int m = (int)(rnd() % 120u);
        for (uint8_t i = 0; i < n; i++) fs[i] = (uint16_t)(rnd() % 200u);
        for (int k = 0; k < m; k++) {                                      /* calls go only to higher numbers: no cycle */
            uint8_t x = (uint8_t)(rnd() % n), y = (uint8_t)(rnd() % n);
            if (x == y) { k--; if (n == 1u) { m = 0; break; } continue; }
            a[k] = x < y ? x : y; b[k] = x < y ? y : x;
        }
        /* shuffle the numbers so that the order is not given away (main stays 0) */
        uint8_t perm[64]; for (uint8_t i = 0; i < n; i++) perm[i] = i;
        for (uint8_t i = (uint8_t)(n - 1u); i > 1; i--) { uint8_t j = (uint8_t)(1u + rnd() % i), s = perm[i]; perm[i] = perm[j]; perm[j] = s; }
        uint16_t f2[64]; uint8_t a2[400], b2[400];
        for (uint8_t i = 0; i < n; i++) f2[perm[i]] = fs[i];
        for (int k = 0; k < m; k++) { a2[k] = perm[a[k]]; b2[k] = perm[b[k]]; }
        uint16_t irq = (uint16_t)(rnd() % 100u);
        CHECK(worst_stack(f2, n, a2, b2, m, irq) == brute(f2, 0, a2, b2, m) + irq);
    }
    return check_report("P1.04");
}
