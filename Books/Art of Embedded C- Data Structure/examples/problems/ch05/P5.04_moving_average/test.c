/* P5.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    ma_t m; ma_init(&m, 2);
    CHECK(ma_step(&m, 4) == 1 && ma_step(&m, 8) == 3 && ma_step(&m, 12) == 6 && ma_step(&m, 16) == 10 && ma_step(&m, 20) == 14);
    ma_init(&m, 0); CHECK(ma_step(&m, -7) == -7 && ma_step(&m, 9) == 9);
    uint32_t q = 23u;
    for (uint8_t k = 0; k <= 6; k++) {
        ma_t a; ma_init(&a, k); int32_t hist[64] = { 0 }; uint32_t n = 1u << k;
        for (int t = 0; t < 20000; t++) {
            q = q * 1664525u + 1013904223u; q15_t x = (q15_t)(t < 3000 ? (q & 0x100u ? 32767 : -32768) : (int16_t)(q >> 16));
            for (uint32_t i = n - 1u; i > 0u; i--) hist[i] = hist[i - 1u];
            hist[0] = x; int32_t s = 0; for (uint32_t i = 0; i < n; i++) s += hist[i];
            CHECK(ma_step(&a, x) == (q15_t)((s + (int32_t)(n / 2u)) >> k));
        }
    }
    return check_report("P5.04");
}
