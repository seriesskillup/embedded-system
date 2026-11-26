/* P8.06 — tests. Build and run:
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
    uint32_t ids[600], used, mx;
    for (uint32_t i = 0; i < 16; i++) ids[i] = 0x2F31A000u + 16u * i;
    hash_quality(ids, 16, 5, &used, &mx); CHECK(used == 13 && mx == 3);
    hash_quality(ids, 0, 5, &used, &mx); CHECK(used == 0 && mx == 0);
    for (uint32_t i = 0; i < 4; i++) ids[i] = 0x12345678u;
    hash_quality(ids, 4, 3, &used, &mx); CHECK(used == 1 && mx == 4);
    uint32_t q = 1u;
    for (int trial = 0; trial < 500; trial++) {
        q = q * 1664525u + 1013904223u; unsigned bits = 1u + (q >> 8) % 10u; size_t n = (q >> 16) % 600u;
        for (size_t i = 0; i < n; i++) { q = q * 1664525u + 1013904223u; ids[i] = q; }
        uint32_t cnt[1024] = { 0 }, wu = 0, wm = 0;
        for (size_t i = 0; i < n; i++) cnt[hash_mix32(ids[i], bits)]++;
        for (uint32_t s = 0; s < (1u << bits); s++) { if (cnt[s]) wu++; if (cnt[s] > wm) wm = cnt[s]; }
        hash_quality(ids, n, bits, &used, &mx); CHECK(used == wu && mx == wm);
    }
    return check_report("P8.06");
}
