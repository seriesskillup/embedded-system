/* P2.05 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 17u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    uint32_t w[8] = { 1u, 0, 0, 0, 0, 0, 0, 0xFFFFFFFFu };
    CHECK(ring_count(w, 250, 10) == 7u);
    CHECK(ring_count(w, 0, 256) == 33u && ring_count(w, 5, 0) == 0u && ring_count(w, 224, 32) == 32u);
    for (int t = 0; t < 400; t++) {
        for (int i = 0; i < 8; i++) w[i] = rnd() & rnd();
        for (unsigned f = 0; f < 256; f += 1u + rnd() % 7u)
            for (unsigned n = 0; n <= 256; n += 1u + rnd() % 9u) {
                unsigned c = 0; for (unsigned k = 0; k < n; k++) { unsigned b = (f + k) & 255u; c += (w[b >> 5] >> (b & 31u)) & 1u; }
                CHECK(ring_count(w, f, n) == c);
            }
    }
    return check_report("P2.05");
}
