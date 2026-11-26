/* P4.07 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 5u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
int main(void)
{
    pair_box_t b; memset(&b, 0, sizeof b); int16_t t; uint16_t mv;
    CHECK(pair_put(&b, 231, 3301));
    CHECK(!pair_put(&b, 232, 3299) && b.skipped == 1u);
    CHECK(pair_take(&b, &t, &mv) && t == 231 && mv == 3301);
    CHECK(!pair_take(&b, &t, &mv));
    memset(&b, 0, sizeof b);
    int ok = 1; uint32_t puts = 0, takes = 0;
    for (int i = 0; i < 100000 && ok; i++) {                 /* every pair taken is one pair put: mv = 3000 + t */
        if (rnd() % 3u) { int16_t v = (int16_t)(rnd() % 400u); if (pair_put(&b, v, (uint16_t)(3000 + v))) puts++; }
        else if (pair_take(&b, &t, &mv)) { takes++; ok = mv == (uint16_t)(3000 + t); }
    }
    CHECK(ok && (puts == takes || puts == takes + 1u));
    return check_report("P4.07");
}
