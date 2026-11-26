/* P8.09 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    const uint16_t a[8] = { 100, 4, 101, 200, 1, 3, 2, 101 };
    CHECK(longest_run(a, 8) == 4u); CHECK(longest_run(a, 0) == 0u); CHECK(longest_run(a, 1) == 1u);
    uint32_t r = 4u;
    for (int trial = 0; trial < 300; trial++) {
        uint16_t x[1000]; size_t n = (size_t)(trial * 3 % 1001);
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; x[i] = (uint16_t)((r >> 16) % (20u + (uint32_t)trial * 7u)); }
        static uint8_t in[65536]; for (size_t i = 0; i < n; i++) in[x[i]] = 1;
        uint32_t best = 0, cur = 0;
        for (uint32_t v = 0; v < 65536u; v++) { if (in[v]) { cur++; if (cur > best) best = cur; } else cur = 0; }
        for (size_t i = 0; i < n; i++) in[x[i]] = 0;
        CHECK(longest_run(x, n) == best);
    }
    return check_report("P8.09");
}
