/* P12.06 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 7u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
int main(void)
{
    static uint8_t c[17][17]; uint16_t d[17]; uint8_t p[17];
    memset(c, 0, sizeof c);
    c[0][1] = c[1][0] = 1; c[1][3] = c[3][1] = 4; c[3][2] = c[2][3] = 1; c[2][0] = c[0][2] = 1;
    routes(c, 4, 0, d, p);
    CHECK(d[0] == 0 && d[3] == 2u && p[3] == 2u && p[0] == 0xFFu && d[1] == 1u);
    for (int t = 0; t < 1000; t++) {
        uint8_t n = (uint8_t)(1u + rnd() % 17u), s = (uint8_t)(rnd() % n);
        memset(c, 0, sizeof c);
        for (uint8_t i = 0; i < n; i++) for (uint8_t j = (uint8_t)(i + 1u); j < n; j++)
            if (rnd() % 100u < 25u) { static const uint8_t k[3] = { 1, 2, 4 }; c[i][j] = c[j][i] = k[rnd() % 3u]; }
        uint16_t w[17]; for (uint8_t v = 0; v < n; v++) w[v] = v == s ? 0u : 0xFFFFu;
        for (int it = 0; it < 17; it++) for (uint8_t i = 0; i < n; i++) for (uint8_t j = 0; j < n; j++)   /* Bellman-Ford */
            if (c[i][j] && w[i] != 0xFFFFu && w[i] + c[i][j] < w[j]) w[j] = (uint16_t)(w[i] + c[i][j]);
        routes(c, n, s, d, p);
        int ok = 1;
        for (uint8_t v = 0; v < n; v++) {
            ok = ok && d[v] == w[v];
            if (v != s && d[v] != 0xFFFFu) ok = ok && p[v] < n && c[p[v]][v] && d[p[v]] + c[p[v]][v] == d[v];
            else ok = ok && p[v] == 0xFFu;
        }
        CHECK(ok);
    }
    return check_report("P12.06");
}
