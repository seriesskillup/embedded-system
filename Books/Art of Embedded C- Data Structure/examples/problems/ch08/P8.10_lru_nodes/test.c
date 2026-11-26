/* P8.10 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    lru_init();
    uint16_t v;
    for (uint32_t i = 1; i <= 8; i++) lru_put(i, (uint16_t)(i * 10u));
    CHECK(lru_get(1, &v) && v == 10u);
    lru_put(9, 90);
    CHECK(!lru_get(2, &v)); CHECK(lru_get(1, &v)); CHECK(lru_get(9, &v) && v == 90u);
    lru_put(3, 33); CHECK(lru_get(3, &v) && v == 33u);
    /* against a simple reference */
    lru_init();
    uint32_t ref_id[LRU_CAP]; uint16_t ref_v[LRU_CAP]; uint32_t ref_t[LRU_CAP]; int rn = 0; uint32_t now = 0;
    uint32_t r = 77u;
    for (int op = 0; op < 20000; op++) {
        r = r * 1664525u + 1013904223u; uint32_t id = 1u + (r >> 16) % 14u; now++;
        int k = -1; for (int q = 0; q < rn; q++) if (ref_id[q] == id) k = q;
        if ((r >> 8) & 1u) {
            bool got = lru_get(id, &v);
            CHECK(got == (k >= 0)); if (k >= 0) { CHECK(v == ref_v[k]); ref_t[k] = now; }
        } else {
            uint16_t val = (uint16_t)(r >> 3);
            lru_put(id, val);
            if (k < 0) { if (rn < LRU_CAP) k = rn++; else { k = 0; for (int q = 1; q < rn; q++) if (ref_t[q] < ref_t[k]) k = q; } ref_id[k] = id; }
            ref_v[k] = val; ref_t[k] = now;
        }
    }
    return check_report("P8.10");
}
