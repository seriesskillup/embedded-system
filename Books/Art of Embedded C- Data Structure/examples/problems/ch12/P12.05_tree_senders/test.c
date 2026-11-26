/* P12.05 — tests. Build and run:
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
    uint8_t p[32]; uint8_t d;
    for (int i = 0; i < 32; i++) p[i] = 0xFFu;
    p[0] = 16; p[1] = 0; p[2] = 0; p[3] = 2;
    CHECK(senders(p, 17, &d) == ((1u << 16) | 1u | 4u) && d == 3u);
    for (int t = 0; t < 2000; t++) {
        uint8_t n = (uint8_t)(1u + rnd() % 32u), order[32];
        for (uint8_t i = 0; i < n; i++) order[i] = i;
        for (uint8_t i = (uint8_t)(n - 1u); i > 0; i--) { uint8_t j = (uint8_t)(rnd() % (i + 1u)), x = order[i]; order[i] = order[j]; order[j] = x; }
        for (int i = 0; i < 32; i++) p[i] = 0xFFu;
        uint8_t in = (uint8_t)(1u + rnd() % n);                          /* order[0] is the root; the next in-1 join */
        for (uint8_t k = 1; k < in; k++) p[order[k]] = order[rnd() % k];
        uint32_t want = 0; uint8_t wd = 0;
        for (uint8_t v = 0; v < n; v++) { if (p[v] != 0xFFu) want |= 1u << p[v]; uint8_t h = 0; for (uint8_t x = v; p[x] != 0xFFu; x = p[x]) h++; if (h > wd) wd = h; }
        CHECK(senders(p, n, &d) == want && d == wd);
    }
    return check_report("P12.05");
}
