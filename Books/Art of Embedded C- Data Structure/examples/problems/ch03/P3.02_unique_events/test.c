/* P3.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    uint32_t r = 11u;
    CHECK(unique_sorted((uint16_t *)0, 0u) == 0u);
    for (int t = 0; t < 5000; t++) {
        uint16_t a[30], ref[30];
        size_t n = (size_t)(t % 31), m = 0;
        uint16_t v = 0;
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; v = (uint16_t)(v + (r >> 30)); a[i] = v; }
        for (size_t i = 0; i < n; i++) if (m == 0 || a[i] != ref[m - 1]) ref[m++] = a[i];
        size_t k = unique_sorted(a, n);
        int same = (k == m);
        for (size_t i = 0; i < m && same; i++) if (a[i] != ref[i]) same = 0;
        CHECK(same);
    }
    return check_report("P3.02");
}
