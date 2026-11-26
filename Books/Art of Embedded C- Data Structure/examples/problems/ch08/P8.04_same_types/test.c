/* P8.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    const uint8_t a[3] = { 'D', 'H', 'D' }, b[3] = { 'D', 'D', 'H' }, c[2] = { 'D', 'H' }, d[2] = { 'D', 'D' };
    CHECK(same_types(a, 3, b, 3));
    CHECK(!same_types(c, 2, d, 2));
    CHECK(!same_types(a, 3, c, 2));
    CHECK(same_types(a, 0, b, 0));
    uint32_t r = 3u;
    for (int trial = 0; trial < 500; trial++) {
        uint8_t x[100], y[100]; size_t n = (size_t)(trial % 100);
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; x[i] = (uint8_t)(r >> 24); }
        for (size_t i = 0; i < n; i++) y[i] = x[n - 1 - i];
        CHECK(same_types(x, n, y, n));
        if (n > 0) { y[r % n] ^= 0x10u; CHECK(!same_types(x, n, y, n)); }
    }
    return check_report("P8.04");
}
