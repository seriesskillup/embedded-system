/* P12.04 — tests. Build and run:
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
int main(void)
{
    const uint8_t a1[] = { 0, 1, 0, 0 }, b1[] = { 1, 2, 2, 1 }; int out[300];
    CHECK(loop_links(3, a1, b1, 4, out) == 2 && out[0] == 2 && out[1] == 3);
    uint8_t a[300], b[300];
    for (int t = 0; t < 1000; t++) {
        uint8_t n = (uint8_t)(1u + rnd() % 32u); int m = (int)(rnd() % 300u);
        for (int k = 0; k < m; k++) { a[k] = (uint8_t)(rnd() % n); b[k] = (uint8_t)(rnd() % n); }
        int got = loop_links(n, a, b, m, out);
        /* the reference: labels, relabelled at each join */
        uint8_t lab[32]; for (uint8_t i = 0; i < n; i++) lab[i] = i;
        int w = 0, ok = 1;
        for (int k = 0; k < m; k++) {
            if (lab[a[k]] == lab[b[k]]) { ok = ok && w < got && out[w] == k; w++; }
            else { uint8_t from = lab[b[k]], to = lab[a[k]]; for (uint8_t i = 0; i < n; i++) if (lab[i] == from) lab[i] = to; }
        }
        CHECK(ok && got == w && m - got <= n - 1);
    }
    return check_report("P12.04");
}
