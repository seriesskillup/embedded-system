/* P2.10 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 23u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint16_t out[65536];

int main(void)
{
    CHECK(sub_subsets(0xA, out) == 4u && out[0] == 0xA && out[1] == 0x8 && out[2] == 0x2 && out[3] == 0x0);
    CHECK(sub_subsets(0, out) == 1u && out[0] == 0);
    CHECK(sub_subsets(0xFFFF, out) == 65536u && out[0] == 0xFFFF && out[65535] == 0);
    for (int t = 0; t < 300; t++) {
        uint16_t r = (uint16_t)(rnd() & rnd() & 0xFFFFu);
        size_t n = sub_subsets(r, out);
        unsigned bits = 0; for (int k = 0; k < 16; k++) bits += (r >> k) & 1u;
        CHECK(n == ((size_t)1 << bits));
        for (size_t i = 0; i < n; i++) { CHECK((out[i] & ~r) == 0); if (i) CHECK(out[i] < out[i - 1]); }
    }
    return check_report("P2.10");
}
