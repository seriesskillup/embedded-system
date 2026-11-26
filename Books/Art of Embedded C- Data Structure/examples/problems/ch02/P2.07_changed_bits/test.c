/* P2.07 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(changed_bits(0x0Fu, 0x0Cu) == 2); CHECK(changed_bits(5u, 5u) == 0);
    CHECK(changed_bits(0u, 0xFFFFFFFFu) == 32);
    for (uint32_t i = 0, r = 7u; i < 100000; i++) { r = r * 1664525u + 1013904223u; uint32_t s = r * 2654435761u; CHECK(changed_bits(r, s) == ref_popcount(r ^ s)); }
    return check_report("P2.07");
}
