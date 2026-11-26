/* P2.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(is_pow2(64u)); CHECK(!is_pow2(96u)); CHECK(!is_pow2(0u)); CHECK(is_pow2(1u));
    CHECK(is_pow2(0x80000000u)); CHECK(!is_pow2(0xFFFFFFFFu));
    for (uint32_t x = 0; x < 70000u; x++) CHECK(is_pow2(x) == (x != 0u && ref_popcount(x) == 1));
    return check_report("P2.04");
}
