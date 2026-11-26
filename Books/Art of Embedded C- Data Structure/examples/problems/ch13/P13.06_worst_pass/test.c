/* P13.06 — tests. Build and run:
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
    step_t s[4] = { { "ring", 2, 64, true }, { "packet", 300, 1, true }, { "mesh", 900, 1, false }, { "save", 4000, 1, false } };
    int w = 9;
    CHECK(worst_pass(s, 4, &w) == 4428u && w == 3);
    CHECK(worst_pass(s, 2, &w) == 428u && w == -1);
    CHECK(worst_pass(s, 0, &w) == 0u && w == -1);
    for (int t = 0; t < 5000; t++) {
        step_t q[10]; size_t n = rnd() % 11u; uint32_t sum = 0, best = 0; int bi = -1;
        for (size_t i = 0; i < n; i++) {
            q[i] = (step_t){ "x", rnd() % 1000u, rnd() % 64u, (rnd() % 2u) == 0u };
            uint32_t c = q[i].us_per_item * q[i].max_items;
            if (q[i].every) sum += c; else if (bi < 0 || c > best) { best = c; bi = (int)i; }
        }
        CHECK(worst_pass(q, n, &w) == sum + best && w == bi);
    }
    return check_report("P13.06");
}
