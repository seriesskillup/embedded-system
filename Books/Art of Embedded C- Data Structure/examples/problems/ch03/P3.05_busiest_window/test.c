/* P3.05 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    { const uint16_t x[6] = {1, 3, 2, 6, 1, 1}; CHECK(busiest_window(x, 6, 2) == 2u); CHECK(busiest_window(x, 6, 6) == 0u); CHECK(busiest_window(x, 6, 1) == 3u); }
    uint32_t r = 9u;
    for (int t = 0; t < 3000; t++) {
        uint16_t x[40]; size_t n = (size_t)(1 + t % 40), w = (size_t)(1 + (t / 40) % n), best = 0; uint32_t bs = 0;
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; x[i] = (uint16_t)(r >> 16); }
        for (size_t s = 0; s + w <= n; s++) { uint32_t sum = 0; for (size_t i = s; i < s + w; i++) sum += x[i]; if (s == 0 || sum > bs) { bs = sum; best = s; } }
        CHECK(busiest_window(x, n, w) == best);
    }
    return check_report("P3.05");
}
