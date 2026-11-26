/* P3.07 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    { const uint16_t a[5] = {10, 20, 30, 30, 40}; CHECK(find_u16(a, 5, 30) == 2); CHECK(find_u16(a, 5, 25) == -1); CHECK(find_u16(a, 5, 50) == -1); CHECK(find_u16(a, 5, 10) == 0); }
    CHECK(find_u16((const uint16_t *)0, 0, 1) == -1);
    uint32_t r = 4u;
    for (int t = 0; t < 3000; t++) {
        uint16_t a[64]; size_t n = (size_t)(t % 65); uint16_t v = 0;
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; v = (uint16_t)(v + (r >> 30)); a[i] = v; }
        for (uint16_t key = 0; key <= (uint16_t)(v + 2u); key++) {
            int32_t want = -1;
            for (size_t i = 0; i < n; i++) if (a[i] == key) { want = (int32_t)i; break; }
            CHECK(find_u16(a, n, key) == want);
        }
    }
    return check_report("P3.07");
}
