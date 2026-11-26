/* P9.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static bool before(uint32_t a, uint32_t b) { return (int32_t)(a - b) < 0; }

int main(void)
{
    rec_t a[2] = { {5, 0, 50}, {9, 0, 90} }, b[3] = { {3, 1, 30}, {9, 1, 91}, {12, 1, 120} }, o[8];
    const rec_t *L[2] = { a, b }; size_t n[2] = { 2, 3 };
    CHECK(merge_logs(L, n, 2, o) == 5);
    CHECK(o[0].t == 3 && o[1].t == 5 && o[2].t == 9 && o[2].node == 0 && o[3].t == 9 && o[3].node == 1 && o[4].t == 12);
    CHECK(merge_logs(L, n, 0, o) == 0);
    static rec_t logs[16][200], out[3200]; const rec_t *ptr[16]; size_t len[16]; uint32_t q = 3u;
    for (int trial = 0; trial < 300; trial++) {
        size_t k = 1 + (size_t)trial % 16, total = 0; uint32_t base = (trial % 3 == 0) ? 0xFFFFF000u : (uint32_t)trial * 1000u;
        for (size_t i = 0; i < k; i++) {
            q = q * 1664525u + 1013904223u; len[i] = (q >> 20) % 200u; uint32_t t = base;
            for (size_t j = 0; j < len[i]; j++) { q = q * 1664525u + 1013904223u; t += (q >> 24) % 50u; logs[i][j] = (rec_t){ t, (uint8_t)i, (uint16_t)j }; }
            ptr[i] = logs[i]; total += len[i];
        }
        CHECK(merge_logs(ptr, len, k, out) == total);
        size_t seen[16] = {0};
        for (size_t j = 0; j < total; j++) {
            uint8_t nd = out[j].node; CHECK(nd < k && seen[nd] < len[nd] && out[j].value == seen[nd] && out[j].t == logs[nd][seen[nd]].t); seen[nd]++;
            if (j) { CHECK(!before(out[j].t, out[j - 1].t)); if (out[j].t == out[j - 1].t) CHECK(out[j - 1].node <= nd); }
        }
    }
    return check_report("P9.02");
}
