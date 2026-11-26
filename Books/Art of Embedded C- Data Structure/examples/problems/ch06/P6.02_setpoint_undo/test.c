/* P6.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    sp_hist_t h; memset(&h, 0, sizeof h);
    int16_t v;
    CHECK(sp_min(&h) == INT16_MAX && !sp_pop(&h, &v));
    CHECK(sp_push(&h, 210) && sp_push(&h, 180) && sp_push(&h, 195) && sp_min(&h) == 180);
    CHECK(sp_pop(&h, &v) && v == 195 && sp_min(&h) == 180);
    CHECK(sp_pop(&h, &v) && v == 180 && sp_min(&h) == 210);
    memset(&h, 0, sizeof h);
    int16_t ref[16]; int n = 0; uint32_t r = 3u;
    for (int t = 0; t < 50000; t++) {
        r = r * 1664525u + 1013904223u;
        if ((r >> 28) < 9u) {
            int16_t x = (int16_t)(50 + (r >> 8) % 250u);
            bool ok = sp_push(&h, x);
            CHECK(ok == (n < 16));
            if (n < 16) ref[n++] = x;
        } else {
            bool ok = sp_pop(&h, &v);
            CHECK(ok == (n > 0));
            if (n > 0) { n--; CHECK(v == ref[n]); }
        }
        int16_t m = INT16_MAX; for (int i = 0; i < n; i++) if (ref[i] < m) m = ref[i];
        CHECK(sp_min(&h) == m);
    }
    return check_report("P6.02");
}
