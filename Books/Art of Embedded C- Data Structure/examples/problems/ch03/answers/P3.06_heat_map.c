/* P3.06 — sample answer. Try the problem first! */
#include "../P3.06_heat_map/problem.h"

void heat_build(const uint16_t px[8][8], uint32_t pre[9][9])
{
    for (int c = 0; c <= 8; c++) pre[0][c] = 0u;
    for (int r = 0; r < 8; r++) {
        pre[r + 1][0] = 0u;
        for (int c = 0; c < 8; c++)
            pre[r + 1][c + 1] = px[r][c] + pre[r][c + 1] + pre[r + 1][c] - pre[r][c];
    }
}

uint32_t heat_sum(const uint32_t pre[9][9], int r0, int c0, int r1, int c1)
{
    return pre[r1][c1] - pre[r0][c1] - pre[r1][c0] + pre[r0][c0];   /* unsigned: exact, see §3.3.1 */
}
