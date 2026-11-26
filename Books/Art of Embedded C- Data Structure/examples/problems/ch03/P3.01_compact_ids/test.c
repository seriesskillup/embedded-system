/* P3.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    uint32_t r = 7u;
    for (int t = 0; t < 5000; t++) {
        uint8_t a[20], ref[20] = {0};
        size_t n = (size_t)(t % 21), m = 0;
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; a[i] = (uint8_t)((r >> 24) % 3u == 0u ? 0u : (r >> 16) & 0xFFu); }
        for (size_t i = 0; i < n; i++) if (a[i] != 0u) ref[m++] = a[i];
        size_t k = compact_nonzero(a, n);
        int same = 1;
        for (size_t i = 0; i < n; i++) if (a[i] != ref[i]) same = 0;
        CHECK(k == m && same);
    }
    { uint8_t a[6] = {3, 0, 7, 0, 0, 5}; CHECK(compact_nonzero(a, 6) == 3u && a[0] == 3 && a[1] == 7 && a[2] == 5 && a[3] == 0 && a[5] == 0); }
    return check_report("P3.01");
}
