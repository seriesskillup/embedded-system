/* P1.05 — tests. Build and run:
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
    const uint16_t v[] = { 0xABC, 0x123 }; uint8_t o[3];
    CHECK(pack12(v, 2, o) == 3u && o[0] == 0xAB && o[1] == 0xC1 && o[2] == 0x23);
    CHECK(unpack12(o, 0) == 0xABC && unpack12(o, 1) == 0x123);
    static uint16_t r[120]; static uint8_t p[180];
    for (int t = 0; t < 500; t++) {
        size_t n = 2u * (rnd() % 61u);
        for (size_t i = 0; i < n; i++) r[i] = (uint16_t)(rnd() & 0xFFFu);
        CHECK(pack12(r, n, p) == 3u * n / 2u);
        int ok = 1; for (size_t i = 0; i < n; i++) ok = ok && unpack12(p, i) == r[i];
        CHECK(ok);
    }
    return check_report("P1.05");
}
