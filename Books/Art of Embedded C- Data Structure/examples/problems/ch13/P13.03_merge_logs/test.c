/* P13.03 — tests. Build and run:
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
static bool before(uint32_t x, uint32_t y) { return (int32_t)(x - y) < 0; }
int main(void)
{
    logline_t a[2] = { { 100, 1, 0 }, { 300, 1, 1 } }, b[2] = { { 200, 2, 0 }, { 300, 2, 1 } }, o[64];
    CHECK(merge_logs(a, 2, b, 2, o) == 4u);
    CHECK(o[0].t_ms == 100u && o[1].t_ms == 200u && o[2].t_ms == 300u && o[2].kind == 1u && o[3].kind == 2u);
    CHECK(merge_logs(a, 0, b, 2, o) == 2u && o[0].kind == 2u);
    for (int t = 0; t < 3000; t++) {
        logline_t x[32], y[32]; size_t nx = rnd() % 33u, ny = rnd() % 33u;
        uint32_t base = rnd(), tx = base, ty = base;          /* near any point of the clock, also across the wrap */
        for (size_t i = 0; i < nx; i++) { tx += rnd() % 50u; x[i] = (logline_t){ tx, 1, (uint16_t)i }; }
        for (size_t i = 0; i < ny; i++) { ty += rnd() % 50u; y[i] = (logline_t){ ty, 2, (uint16_t)i }; }
        size_t n = merge_logs(x, nx, y, ny, o);
        bool ok = n == nx + ny; size_t cx = 0, cy = 0;
        for (size_t i = 0; i < n && ok; i++) {
            if (i > 0) ok = !before(o[i].t_ms, o[i - 1].t_ms) && !(o[i].t_ms == o[i - 1].t_ms && o[i].kind == 1u && o[i - 1].kind == 2u);
            if (o[i].kind == 1u) ok = ok && o[i].arg == cx++; else ok = ok && o[i].arg == cy++;
        }
        CHECK(ok && cx == nx && cy == ny);
    }
    return check_report("P13.03");
}
