/* P11.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static void ref_add(uint32_t *t, uint32_t i, uint32_t d) { for (uint32_t j = i + 1u; j <= FB_N; j += j & (0u - j)) t[j] += d; }

int main(void)
{
    uint32_t c[FB_N] = { 0, 3, 5, 2, 0, 1, 0, 1 }, t[FB_N + 1u];
    fen_build(t, c);
    CHECK(t[1] == 0 && t[2] == 3 && t[3] == 5 && t[4] == 10 && t[5] == 0 && t[6] == 1 && t[7] == 0 && t[8] == 12);
    CHECK(t[16] == 12 && t[32] == 12 && t[64] == 12 && t[12] == 0);
    uint32_t q = 7u;
    for (int trial = 0; trial < 2000; trial++) {
        uint32_t ref[FB_N + 1u] = { 0 };
        for (uint32_t i = 0; i < FB_N; i++) { q = q * 1664525u + 1013904223u; c[i] = (q >> 24) % 20u; if ((q >> 8) % 3u == 0) c[i] = 0; ref_add(ref, i, c[i]); }
        for (uint32_t j = 0; j <= FB_N; j++) t[j] = 0xDEADu;
        fen_build(t, c);
        bool same = true; for (uint32_t j = 1; j <= FB_N; j++) if (t[j] != ref[j]) same = false;
        CHECK(same);
    }
    return check_report("P11.02");
}
