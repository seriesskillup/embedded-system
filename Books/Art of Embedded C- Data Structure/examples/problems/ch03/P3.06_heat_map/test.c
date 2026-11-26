/* P3.06 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    uint16_t px[8][8]; uint32_t pre[9][9]; uint32_t r = 1u;
    for (int t = 0; t < 50; t++) {
        for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) { r = r * 1664525u + 1013904223u; px[i][j] = (uint16_t)(t == 0 ? 1u : r >> 20); }
        heat_build((const uint16_t (*)[8])px, pre);
        for (int r0 = 0; r0 <= 8; r0++) for (int r1 = r0; r1 <= 8; r1++)
            for (int c0 = 0; c0 <= 8; c0++) for (int c1 = c0; c1 <= 8; c1++) {
                uint32_t s = 0;
                for (int i = r0; i < r1; i++) for (int j = c0; j < c1; j++) s += px[i][j];
                CHECK(heat_sum((const uint32_t (*)[9])pre, r0, c0, r1, c1) == s);
            }
    }
    return check_report("P3.06");
}
