/* P8.12 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(fabs(p_shared(16, 32) - 0.98960) < 1e-4);
    CHECK(fabs(p_shared(2, 32) - 1.0 / 32.0) < 1e-12);
    CHECK(p_shared(0, 32) == 0.0 && p_shared(1, 32) == 0.0 && p_shared(33, 32) == 1.0);
    CHECK(fabs(p_shared(23, 365) - 0.5073) < 1e-3 && fabs(p_shared(300, 65536) - 0.4961) < 1e-3);
    CHECK(n_for_half(32) == 7 && n_for_half(365) == 23 && n_for_half(65536) == 302 && n_for_half(1) == 2);
    for (unsigned m = 1; m < 400; m++) {
        unsigned k = n_for_half(m); CHECK(p_shared(k, m) >= 0.5 && (k < 2 || p_shared(k - 1, m) < 0.5));
    }
    return check_report("P8.12");
}
