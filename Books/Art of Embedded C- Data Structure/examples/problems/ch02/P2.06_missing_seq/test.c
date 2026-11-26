/* P2.06 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    const uint32_t a[] = { 3, 0, 1 };
    CHECK(missing_seq(a, 3) == 2u);
    const uint32_t b[] = { 0 };
    CHECK(missing_seq(b, 1) == 1u);
    static uint32_t big[100000];
    for (uint32_t i = 0, k = 0; i <= 100000u; i++) if (i != 77777u) big[k++] = i;
    CHECK(missing_seq(big, 100000u) == 77777u);
    return check_report("P2.06");
}
