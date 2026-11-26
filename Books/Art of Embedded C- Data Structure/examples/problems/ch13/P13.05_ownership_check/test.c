/* P13.05 — tests. Build and run:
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
static int ref(const owner_row_t *r, int n)
{
    for (int i = 0; i < n; i++) {
        int w = 0; for (int b = 0; b < 3; b++) w += (r[i].writers >> b) & 1;
        bool other = (r[i].readers & ~r[i].writers) != 0;
        if ((w >= 2 && !r[i].crit) || (w == 1 && other && r[i].bits > 32u && !r[i].crit)) return i;
    }
    return -1;
}
int main(void)
{
    owner_row_t t[4] = { { "bytes_in", CTX_RADIO, CTX_MAIN, 32, false }, { "ring wr", CTX_RADIO, CTX_MAIN, 32, false },
                         { "uptime", CTX_TICK, CTX_MAIN, 64, true }, { "event log", CTX_RADIO | CTX_MAIN, CTX_MAIN, 64, true } };
    CHECK(check_owner(t, 4) == -1);
    t[2].crit = false; CHECK(check_owner(t, 4) == 2); t[2].crit = true;
    t[3].crit = false; CHECK(check_owner(t, 4) == 3);
    CHECK(check_owner(t, 0) == -1);
    for (int k = 0; k < 5000; k++) {
        owner_row_t r[10]; int n = (int)(rnd() % 11u);
        for (int i = 0; i < n; i++) { r[i].name = "v"; r[i].writers = (uint8_t)(1u + rnd() % 7u); r[i].readers = (uint8_t)(rnd() % 8u);
                                      r[i].bits = (uint8_t)(8u << (rnd() % 5u)); r[i].crit = (rnd() % 3u) == 0u; }
        CHECK(check_owner(r, n) == ref(r, n));
    }
    return check_report("P13.05");
}
