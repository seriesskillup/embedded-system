/* P13.01 — tests. Build and run:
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
    part_t p[3] = { { "gateway", 5240 }, { "core", 4000 }, { "stack", 2048 } };
    size_t w = 99;
    CHECK(budget(p, 3, 32768, 10, &w) == 18203 && w == 0u);
    CHECK(budget(p, 0, 1000, 0, &w) == 1000 && w == 0u);
    part_t big[2] = { { "a", 20000 }, { "b", 20000 } };
    CHECK(budget(big, 2, 32768, 5, &w) == 32768 - 40000 - 1639 && w == 0u);
    for (int t = 0; t < 3000; t++) {
        part_t q[12]; size_t n = rnd() % 13u; uint32_t sum = 0; size_t bi = 0;
        for (size_t i = 0; i < n; i++) { q[i].name = "x"; q[i].bytes = rnd() % 9000u; sum += q[i].bytes; if (q[i].bytes > q[bi].bytes) bi = i; }
        uint32_t ram = 8192u + rnd() % 65536u, pct = rnd() % 30u;
        int32_t want = (int32_t)ram - (int32_t)sum - (int32_t)((ram * pct + 99u) / 100u);
        CHECK(budget(q, n, ram, pct, &w) == want && w == (n ? bi : 0u));
    }
    return check_report("P13.01");
}
