/* P1.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

#include <time.h>
static uint32_t rs = 11u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static int cmp(const void *x, const void *y) { return (int)*(const uint16_t *)x - (int)*(const uint16_t *)y; }
int main(void)
{
    const uint16_t l[] = { 10, 12, 17, 20, 26 }; size_t i, j;
    CHECK(pair_for(l, 5, 37, &i, &j) && l[i] + l[j] == 37 && i < j);
    CHECK(!pair_for(l, 5, 100, &i, &j) && !pair_for(l, 0, 0, &i, &j) && !pair_for(l, 1, 20, &i, &j));
    static uint16_t a[20000];
    for (int t = 0; t < 300; t++) {
        size_t n = rnd() % 300u; for (size_t k = 0; k < n; k++) a[k] = (uint16_t)(10u + rnd() % 60u);
        qsort(a, n, sizeof a[0], cmp);
        uint32_t s = 20u + rnd() % 120u; bool want = false;
        for (size_t x = 0; x < n && !want; x++) for (size_t y = x + 1u; y < n; y++) if ((uint32_t)a[x] + a[y] == s) { want = true; break; }
        bool got = pair_for(a, n, s, &i, &j);
        CHECK(got == want && (!got || (i < j && j < n && (uint32_t)a[i] + a[j] == s)));
    }
    for (size_t k = 0; k < 20000u; k++) a[k] = (uint16_t)(2u * k);           /* only even sums: an odd space is never found */
    clock_t c0 = clock(); bool g = pair_for(a, 20000, 39999u, &i, &j); double dt = (double)(clock() - c0) / CLOCKS_PER_SEC;
    CHECK(!g && dt < 0.05);                                                    /* O(n^2) takes far longer */
    return check_report("P1.02");
}
