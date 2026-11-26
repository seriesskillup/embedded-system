/* P2.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    uint8_t t[256];
    bits_table(t);
    for (unsigned i = 0; i < 256; i++) CHECK(t[i] == ref_popcount(i));
    return check_report("P2.02");
}
