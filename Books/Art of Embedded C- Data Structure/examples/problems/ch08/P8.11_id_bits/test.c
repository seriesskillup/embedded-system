/* P8.11 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(id_bits(300, 0.001) == 26u);
    CHECK(id_bits(23, 0.5) == 9u);
    CHECK(id_bits(1, 0.01) == 1u);
    CHECK(id_bits(2, 0.5) == 1u);
    CHECK(id_bits(16, 0.01) == 14u);
    for (uint32_t n = 2; n < 5000; n = n * 3 / 2 + 1) {
        for (int e = 1; e <= 6; e++) {
            double p = 1.0; for (int q = 0; q < e; q++) p /= 10.0;
            unsigned b = id_bits(n, p);
            CHECK(b >= 1u && b <= 64u);
            double m = ldexp(1.0, (int)b), none = 1.0; for (uint32_t k = 0; k < n; k++) none *= (m - k) / m;
            CHECK(1.0 - none <= p);
            if (b > 1u) { double m2 = ldexp(1.0, (int)b - 1), none2 = 1.0; for (uint32_t k = 0; k < n && none2 > 0; k++) none2 *= (m2 - k > 0 ? (m2 - k) / m2 : 0.0); CHECK(1.0 - none2 > p); }
        }
    }
    return check_report("P8.11");
}
