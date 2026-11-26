/* P8.08 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    const uint32_t a[4] = { 7, 3, 9, 7 };
    CHECK(repeat_within(a, 4, 3)); CHECK(!repeat_within(a, 4, 2)); CHECK(!repeat_within(a, 0, 5)); CHECK(!repeat_within(a, 4, 0));
    uint32_t r = 21u;
    for (int trial = 0; trial < 1000; trial++) {
        uint32_t x[300]; size_t n = (size_t)(trial % 300), k = (size_t)(trial % 33);
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; x[i] = (r >> 12) % (50u + (uint32_t)trial * 13u); }
        bool want = false;
        for (size_t i = 0; i < n && !want; i++) for (size_t j = i + 1; j < n && j <= i + k; j++) if (x[i] == x[j]) { want = true; break; }
        CHECK(repeat_within(x, n, k) == want);
    }
    return check_report("P8.08");
}
