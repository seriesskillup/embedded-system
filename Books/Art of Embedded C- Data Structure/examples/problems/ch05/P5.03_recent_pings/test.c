/* P5.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    ping_q_t q; memset(&q, 0, sizeof q);
    CHECK(recent_ping(&q, 1u) == 1u && recent_ping(&q, 100u) == 2u && recent_ping(&q, 3001u) == 3u && recent_ping(&q, 3002u) == 3u);
    uint32_t r = 21u;
    for (int trial = 0; trial < 50; trial++) {
        memset(&q, 0, sizeof q);
        q.wr = q.rd = 0xFFFFFFF0u + (uint32_t)trial;
        uint32_t now = 0xFFFFF000u + (uint32_t)trial * 7919u;          /* crosses the 2^32 wrap */
        static uint32_t hist[20000]; int h = 0;
        for (int i = 0; i < 20000; i++) {
            r = r * 1664525u + 1013904223u;
            now += 100u + (r >> 16) % 400u;                             /* at most 31 pings in 3 000 ms */
            hist[h++] = now;
            uint32_t want = 0; for (int k = h - 1; k >= 0 && now - hist[k] <= 3000u; k--) want++;
            CHECK(recent_ping(&q, now) == want);
        }
    }
    return check_report("P5.03");
}
