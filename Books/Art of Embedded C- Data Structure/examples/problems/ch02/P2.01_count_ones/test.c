/* P2.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(count_ones(0x58u) == 3);
    CHECK(count_ones(0u) == 0);
    CHECK(count_ones(0xFFFFFFFFu) == 32);
    CHECK(count_ones(0x80000001u) == 2);
    for (uint32_t i = 0, r = 1u; i < 100000; i++) { r = r * 1664525u + 1013904223u; CHECK(count_ones(r) == ref_popcount(r)); }
    return check_report("P2.01");
}
