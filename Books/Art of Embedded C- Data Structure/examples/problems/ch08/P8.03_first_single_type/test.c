/* P8.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    const uint8_t a[6] = { 'D', 'H', 'D', 'X', 'H', 'Y' };
    CHECK(first_single(a, 6) == 3);
    CHECK(first_single(a, 0) == -1);
    const uint8_t b[4] = { 'D', 'D', 'H', 'H' };
    CHECK(first_single(b, 4) == -1);
    uint32_t r = 5u;
    for (int trial = 0; trial < 500; trial++) {
        uint8_t x[200]; size_t n = (size_t)(trial % 200);
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; x[i] = (uint8_t)((r >> 16) % (1u + (uint32_t)trial % 60u)); }
        int want = -1;
        for (size_t i = 0; i < n && want < 0; i++) { int c = 0; for (size_t j = 0; j < n; j++) c += x[j] == x[i]; if (c == 1) want = (int)i; }
        CHECK(first_single(x, n) == want);
    }
    return check_report("P8.03");
}
