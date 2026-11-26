/* P12.03 — tests. Build and run:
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
static int slow(uint8_t n, const uint8_t *a, const uint8_t *b, int m)
{
    if (n <= 1u) return m > 0 ? 0 : -1;
    for (int k = 0; k < m; k++) {
        uint32_t seen = 1u, more = 1u;                     /* a walk from vertex 0 over links 0..k */
        while (more) { more = 0; for (int i = 0; i <= k; i++) {
            if ((seen >> a[i] & 1u) && !(seen >> b[i] & 1u)) { seen |= 1u << b[i]; more = 1; }
            if ((seen >> b[i] & 1u) && !(seen >> a[i] & 1u)) { seen |= 1u << a[i]; more = 1; } } }
        if (seen == (n == 32u ? 0xFFFFFFFFu : (1u << n) - 1u)) return k;
    }
    return -1;
}
int main(void)
{
    const uint8_t a1[] = { 0, 2, 0, 1 }, b1[] = { 1, 3, 1, 2 };
    CHECK(one_group_after(4, a1, b1, 4) == 3);
    CHECK(one_group_after(4, a1, b1, 3) == -1);
    uint8_t a[200], b[200];
    for (int t = 0; t < 1000; t++) {
        uint8_t n = (uint8_t)(2u + rnd() % 31u); int m = (int)(rnd() % 200u);
        for (int k = 0; k < m; k++) { a[k] = (uint8_t)(rnd() % n); b[k] = (uint8_t)(rnd() % n); }
        CHECK(one_group_after(n, a, b, m) == slow(n, a, b, m));
    }
    return check_report("P12.03");
}
