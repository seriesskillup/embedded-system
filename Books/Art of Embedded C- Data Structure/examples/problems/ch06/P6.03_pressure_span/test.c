/* P6.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    span_t s; memset(&s, 0, sizeof s);
    static const uint16_t x[] = { 100, 80, 60, 70, 60, 75, 85 }, want[] = { 1, 1, 1, 2, 1, 4, 6 };
    for (int i = 0; i < 7; i++) CHECK(span_next(&s, x[i]) == want[i]);
    uint32_t r = 11u;
    for (int t = 0; t < 300; t++) {
        memset(&s, 0, sizeof s);
        static uint16_t log_[400];
        int n = 400;
        for (int i = 0; i < n; i++) {
            r = r * 1664525u + 1013904223u;
            log_[i] = (uint16_t)(t % 2 ? 300u + (r >> 16) % 50u : 100u + (uint32_t)i / 3u + (r >> 16) % 5u);
            uint16_t sp = span_next(&s, log_[i]);
            int k = i; while (k > 0 && log_[k - 1] <= log_[i]) k--;
            int ref = i - k + 1;
            if (ref <= 64) CHECK(sp == ref);       /* longer spans depend on the dropped history */
        }
    }
    return check_report("P6.03");
}
