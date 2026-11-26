/* P9.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static int cmp_i16(const void *a, const void *b) { int x = *(const int16_t *)a, y = *(const int16_t *)b; return (x > y) - (x < y); }

int main(void)
{
    pkt_t p[6] = { {1, -70}, {2, -95}, {3, -60}, {4, -101}, {5, -88}, {6, -99} }, o[3];
    CHECK(weakest3(p, 6, o) == 3); CHECK(o[0].rssi == -101 && o[1].rssi == -99 && o[2].rssi == -95 && o[0].id == 4);
    CHECK(weakest3(p, 2, o) == 2); CHECK(o[0].rssi == -95 && o[1].rssi == -70);
    CHECK(weakest3(p, 0, o) == 0);
    uint32_t q = 7u; static pkt_t big[5000]; static int16_t r[5000];
    for (int trial = 0; trial < 300; trial++) {
        size_t n = (size_t)(trial * 17 % 5000);
        for (size_t i = 0; i < n; i++) { q = q * 1664525u + 1013904223u; big[i].id = (uint32_t)i; big[i].rssi = (int16_t)(-40 - (int)((q >> 16) % 71u)); r[i] = big[i].rssi; }
        size_t k = weakest3(big, n, o), want = n < 3 ? n : 3;
        CHECK(k == want);
        qsort(r, n, sizeof r[0], cmp_i16);
        for (size_t i = 0; i < want && i < k; i++) CHECK(o[i].rssi == r[i] && big[o[i].id].rssi == o[i].rssi);
    }
    return check_report("P9.01");
}
