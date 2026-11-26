/* P11.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    mm_t m; mm_init(&m); uint16_t lo, hi;
    mm_range(&m, 0, 64, &lo, &hi); CHECK(lo == 0xFFFFu && hi == 0u);
    const uint16_t v5[5] = { 1310, 1220, 1405, 1180, 1530 };
    for (uint16_t i = 0; i < 5; i++) mm_set(&m, i, v5[i]);
    mm_range(&m, 1, 4, &lo, &hi); CHECK(lo == 1180 && hi == 1405);
    mm_range(&m, 0, 5, &lo, &hi); CHECK(lo == 1180 && hi == 1530);
    mm_range(&m, 5, 64, &lo, &hi); CHECK(lo == 0xFFFFu && hi == 0u);
    uint32_t q = 5u;
    for (int trial = 0; trial < 300; trial++) {
        uint16_t y[MM_N]; bool has[MM_N]; mm_init(&m);
        for (int i = 0; i < (int)MM_N; i++) has[i] = false;
        for (int op = 0; op < 200; op++) {
            q = q * 1664525u + 1013904223u; uint16_t i = (uint16_t)((q >> 8) % MM_N), v = (uint16_t)((q >> 12) % 4096u);
            mm_set(&m, i, v); y[i] = v; has[i] = true;
            q = q * 1664525u + 1013904223u; uint16_t l = (uint16_t)((q >> 8) % MM_N), r = (uint16_t)(l + 1u + (q >> 16) % (MM_N - l));
            uint16_t wl = 0xFFFFu, wh = 0; for (uint16_t j = l; j < r; j++) if (has[j]) { if (y[j] < wl) wl = y[j]; if (y[j] > wh) wh = y[j]; }
            mm_range(&m, l, r, &lo, &hi); CHECK(lo == wl && hi == wh);
        }
    }
    return check_report("P11.03");
}
