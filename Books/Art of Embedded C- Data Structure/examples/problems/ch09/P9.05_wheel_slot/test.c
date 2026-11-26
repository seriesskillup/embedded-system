/* P9.05 — tests. Build and run:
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
    uint32_t sl, r;
    wheel_place(3, 21, 8, 3, &sl, &r); CHECK(sl == 0 && r == 2 && wheel_fire_tick(3, sl, r, 8) == 24);
    wheel_place(3, 5, 8, 3, &sl, &r);  CHECK(sl == 0 && r == 0 && wheel_fire_tick(3, sl, r, 8) == 8);
    wheel_place(7, 8, 8, 3, &sl, &r);  CHECK(sl == 7 && r == 0 && wheel_fire_tick(7, sl, r, 8) == 15);
    wheel_place(7, 9, 8, 3, &sl, &r);  CHECK(sl == 0 && r == 1 && wheel_fire_tick(7, sl, r, 8) == 16);
    uint32_t s = 11u;
    for (int t = 0; t < 100000; t++) {
        s = s * 1664525u + 1013904223u; uint32_t lg = 1u + (s >> 28) % 8u, n = 1u << lg; uint32_t now = s ^ (s << 7);
        s = s * 1664525u + 1013904223u; uint32_t d = 1u + (s >> 12) % 5000u;
        wheel_place(now, d, n, lg, &sl, &r);
        CHECK(sl < n && wheel_fire_tick(now, sl, r, n) == now + d);
    }
    return check_report("P9.05");
}
