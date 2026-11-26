/* P5.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    cq_t q; memset(&q, 0, sizeof q); int16_t v;
    for (int16_t i = 1; i <= 10; i++) CHECK(cq_put(&q, i));
    CHECK(!cq_put(&q, 11) && cq_count(&q) == 10u);
    CHECK(cq_get(&q, &v) && v == 1 && cq_put(&q, 11));
    for (int16_t i = 2; i <= 11; i++) CHECK(cq_get(&q, &v) && v == i);
    CHECK(!cq_get(&q, &v) && cq_count(&q) == 0u);
    int16_t ref[10]; int rh = 0, n = 0; int16_t next = 0; uint32_t r = 8u;
    memset(&q, 0, sizeof q);
    for (int t = 0; t < 100000; t++) {
        r = r * 1664525u + 1013904223u;
        if ((r >> 30) != 0u) { bool ok = cq_put(&q, next); CHECK(ok == (n < 10)); if (n < 10) { ref[(rh + n) % 10] = next; n++; } next++; }
        else { bool ok = cq_get(&q, &v); CHECK(ok == (n > 0)); if (n > 0) { CHECK(v == ref[rh]); rh = (rh + 1) % 10; n--; } }
        CHECK(cq_count(&q) == (uint8_t)n);
    }
    return check_report("P5.02");
}
