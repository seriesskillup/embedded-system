/* P1.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t simulate(uint32_t n)           /* the most comparisons of the lower bound, by running it for every key */
{
    uint32_t worst = 0;
    for (uint32_t k = 0; k <= n; k++) {
        uint32_t lo = 0, hi = n, c = 0;
        while (lo < hi) { uint32_t mid = lo + (hi - lo) / 2u; c++; if (mid < k) lo = mid + 1u; else hi = mid; }
        if (c > worst) worst = c;
    }
    return worst;
}
int main(void)
{
    CHECK(worst_linear(16) == 16u && worst_binary(16) == 5u);
    CHECK(worst_linear(1) == 1u && worst_binary(1) == 1u && worst_binary(0) == 0u && worst_linear(0) == 0u);
    for (uint32_t n = 0; n <= 3000u; n++) CHECK(worst_binary(n) == simulate(n));
    CHECK(worst_binary(0xFFFFFFFFu) == 32u && worst_binary(0x80000000u) == 32u && worst_binary(0x7FFFFFFFu) == 31u);
    return check_report("P1.01");
}
