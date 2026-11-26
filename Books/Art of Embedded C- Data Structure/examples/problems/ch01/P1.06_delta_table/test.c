/* P1.06 — tests. Build and run:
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
int main(void)
{
    const uint16_t a[] = { 100, 103, 101, 110 }; uint16_t b[16]; int8_t d[256];
    CHECK(delta_pack(a, 4, b, d) && b[0] == 100u && d[1] == 3 && d[2] == -2 && d[3] == 9 && delta_get(b, d, 3) == 110u);
    const uint16_t bad[] = { 0, 200 }; CHECK(!delta_pack(bad, 2, b, d));
    const uint16_t edge[] = { 1000, 1127, 999 }; CHECK(delta_pack(edge, 3, b, d) && delta_get(b, d, 2) == 999u);
    static uint16_t in[256];
    for (int t = 0; t < 300; t++) {
        size_t n = 1u + rnd() % 256u; in[0] = (uint16_t)(rnd() % 30000u);
        for (size_t i = 1; i < n; i++) in[i] = (uint16_t)(in[i - 1] + rnd() % 128u - ((i % 16u == 0u) ? 0u : 20u));
        bool want = true; for (size_t i = 1; i < n; i++) { int dd = (int)in[i] - (int)in[i - 1]; if (i % 16u && (dd < -128 || dd > 127)) want = false; }
        bool got = delta_pack(in, n, b, d);
        CHECK(got == want);
        if (got) { int ok = 1; for (size_t i = 0; i < n; i++) ok = ok && delta_get(b, d, i) == in[i]; CHECK(ok); }
    }
    return check_report("P1.06");
}
