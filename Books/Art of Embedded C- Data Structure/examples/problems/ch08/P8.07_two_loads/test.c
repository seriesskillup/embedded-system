/* P8.07 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    const uint16_t a[5] = { 300, 120, 450, 80, 200 };
    size_t i, j;
    CHECK(two_loads(a, 5, 500, &i, &j) && i == 0 && j == 4);
    CHECK(two_loads(a, 5, 530, &i, &j) && i == 2 && j == 3);
    CHECK(!two_loads(a, 5, 1000, &i, &j));
    CHECK(!two_loads(a, 1, 600, &i, &j));
    uint32_t r = 11u;
    for (int trial = 0; trial < 400; trial++) {
        uint16_t x[256]; size_t n = (size_t)(trial % 257 == 256 ? 256 : trial % 257);
        for (size_t k = 0; k < n; k++) { r = r * 1664525u + 1013904223u; x[k] = (uint16_t)(10u + (r >> 16) % 900u); }
        r = r * 1664525u + 1013904223u; uint16_t bud = (uint16_t)(100u + (r >> 16) % 1500u);
        size_t wi = 0, wj = 0; bool want = false;
        for (size_t q = 1; q < n && !want; q++) for (size_t p = 0; p < q; p++) if (x[p] + x[q] == bud) { wi = p; wj = q; want = true; break; }
        bool got = two_loads(x, n, bud, &i, &j);
        CHECK(got == want);
        if (got && want) CHECK(i == wi && j == wj);
    }
    return check_report("P8.07");
}
