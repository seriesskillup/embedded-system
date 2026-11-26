/* P3.08 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdlib.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    int worst = 0;
    for (int32_t a = -3600 * 3; a <= 3600 * 3; a++) {
        int want = (int)lround(32767.0 * sin((double)a * 3.14159265358979323846 / 1800.0));
        int e = abs(sin_ddeg(a) - want);
        if (e > worst) worst = e;
    }
    printf("  worst error %d (Q15 steps)\n", worst);
    CHECK(worst <= 3);
    CHECK(sin_ddeg(300) == 16383); CHECK(sin_ddeg(-900) == -32767); CHECK(sin_ddeg(900) == 32767);
    CHECK(abs(sin_ddeg(2147483647) - (int)lround(32767.0 * sin((double)(2147483647 % 3600) * 3.14159265358979323846 / 1800.0))) <= 3);
    CHECK(abs(sin_ddeg(-2147483647 - 1) - (int)lround(32767.0 * sin((double)(-(2147483647 % 3600) - 1) * 3.14159265358979323846 / 1800.0))) <= 3);
    return check_report("P3.08");
}
