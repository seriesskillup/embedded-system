/* P3.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    { const uint16_t w[6] = {1, 7, 3, 6, 5, 6}; CHECK(balance_index(w, 6) == 3); }
    { const uint16_t w[3] = {1, 2, 3};          CHECK(balance_index(w, 3) == -1); }
    { const uint16_t w[1] = {9};                CHECK(balance_index(w, 1) == 0); }
    CHECK(balance_index((const uint16_t *)0, 0) == -1);
    uint32_t r = 3u;
    for (int t = 0; t < 3000; t++) {
        uint16_t w[25]; size_t n = (size_t)(1 + t % 25); int32_t want = -1;
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; w[i] = (uint16_t)((r >> 24) % 4u); }
        for (size_t i = 0; i < n && want < 0; i++) {
            uint32_t L = 0, R = 0;
            for (size_t k = 0; k < i; k++) L += w[k];
            for (size_t k = i + 1; k < n; k++) R += w[k];
            if (L == R) want = (int32_t)i;
        }
        CHECK(balance_index(w, n) == want);
    }
    return check_report("P3.04");
}
