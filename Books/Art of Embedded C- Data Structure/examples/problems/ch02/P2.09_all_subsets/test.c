/* P2.09 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    uint8_t out[256];
    for (int n = 0; n <= 8; n++) {
        int m = all_subsets(n, out);
        CHECK(m == (1 << n));
        uint8_t seen[256] = { 0 };
        for (int i = 0; i < m && m == (1 << n); i++) { CHECK(out[i] < (1u << n)); CHECK(seen[out[i]] == 0); seen[out[i]] = 1; }
    }
    return check_report("P2.09");
}
