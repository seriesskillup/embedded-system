/* P11.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

void seg_build(segmin_t *s, const uint16_t *x)
{
    for (uint32_t i = 0; i < SEG_N; i++) s->t[SEG_N + i] = x[i];
    for (uint32_t i = SEG_N - 1u; i > 0u; i--) s->t[i] = s->t[2u * i] < s->t[2u * i + 1u] ? s->t[2u * i] : s->t[2u * i + 1u];
}

int main(void)
{
    uint16_t y[SEG_N]; segmin_t s;
    for (uint32_t i = 0; i < SEG_N; i++) y[i] = 0xFFFFu;
    const uint16_t v5[5] = { 1310, 1220, 1405, 1180, 1530 }; for (int i = 0; i < 5; i++) y[i] = v5[i];
    seg_build(&s, y);
    CHECK(first_below(&s, 0, 1300) == 1); CHECK(first_below(&s, 2, 1300) == 3); CHECK(first_below(&s, 4, 1300) == 64);
    CHECK(first_below(&s, 0, 1000) == 64); CHECK(first_below(&s, 63, 0xFFFFu) == 64); CHECK(first_below(&s, 4, 1531) == 4);
    uint32_t q = 3u;
    for (int trial = 0; trial < 3000; trial++) {
        for (uint32_t i = 0; i < SEG_N; i++) { q = q * 1664525u + 1013904223u; y[i] = (uint16_t)(1000u + (q >> 16) % 3000u); }
        seg_build(&s, y);
        for (int k = 0; k < 10; k++) {
            q = q * 1664525u + 1013904223u; uint16_t l = (uint16_t)((q >> 8) % SEG_N), x = (uint16_t)(1000u + (q >> 16) % 3200u);
            uint16_t want = SEG_N; for (uint16_t i = l; i < SEG_N; i++) if (y[i] < x) { want = i; break; }
            CHECK(first_below(&s, l, x) == want);
        }
    }
    return check_report("P11.04");
}
