/* P2.08 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(min_flips(2u, 6u, 5u) == 3); CHECK(min_flips(4u, 2u, 7u) == 1); CHECK(min_flips(1u, 2u, 3u) == 0);
    for (uint32_t i = 0, r = 3u; i < 50000; i++) {
        r = r * 1664525u + 1013904223u; uint32_t a = r, b = r * 69069u + 1u, c = r ^ (r >> 7);
        int e = 0; for (int k = 0; k < 32; k++) { unsigned x = (a >> k) & 1u, y = (b >> k) & 1u, z = (c >> k) & 1u; e += z ? !(x | y) : (int)(x + y); }
        CHECK(min_flips(a, b, c) == e);
    }
    return check_report("P2.08");
}
