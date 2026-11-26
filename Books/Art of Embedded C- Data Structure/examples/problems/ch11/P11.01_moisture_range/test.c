/* P11.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    mr_t m; mr_init(&m); mr_set(&m, 0, 10); mr_set(&m, 1, 20); mr_set(&m, 2, 30);
    CHECK(mr_count(&m, 15, 31) == 2); mr_set(&m, 2, 5); CHECK(mr_count(&m, 15, 31) == 1); CHECK(mr_count(&m, 0, 64) == 3);
    mr_forget(&m, 0); CHECK(mr_count(&m, 0, 64) == 2); mr_forget(&m, 0); CHECK(mr_count(&m, 0, 64) == 2);
    CHECK(mr_count(&m, 7, 7) == 0);
    uint32_t q = 13u; int ref[16];
    for (int trial = 0; trial < 200; trial++) {
        mr_init(&m); for (int i = 0; i < 16; i++) ref[i] = -1;
        for (int op = 0; op < 500; op++) {
            q = q * 1664525u + 1013904223u; uint8_t node = (uint8_t)((q >> 8) % 16u), bin = (uint8_t)((q >> 16) % 64u);
            if ((q >> 28) == 0) { mr_forget(&m, node); ref[node] = -1; } else { mr_set(&m, node, bin); ref[node] = bin; }
            uint8_t a = (uint8_t)((q >> 4) % 65u), b = (uint8_t)((q >> 12) % 65u); if (a > b) { uint8_t t = a; a = b; b = t; }
            uint32_t want = 0; for (int i = 0; i < 16; i++) if (ref[i] >= a && ref[i] < b) want++;
            CHECK(mr_count(&m, a, b) == want);
        }
    }
    return check_report("P11.01");
}
