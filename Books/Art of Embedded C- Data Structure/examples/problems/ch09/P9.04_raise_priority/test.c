/* P9.04 — tests. Build and run:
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
    mq_t q; mq_init(&q); uint8_t id;
    CHECK(mq_add(&q, 1, 10) && mq_add(&q, 2, 30) && mq_add(&q, 3, 20) && !mq_add(&q, 2, 5));
    CHECK(mq_raise(&q, 1, 40) && !mq_raise(&q, 3, 15) && !mq_raise(&q, 9, 50));
    CHECK(mq_pop(&q, &id) && id == 1 && mq_pop(&q, &id) && id == 2 && mq_pop(&q, &id) && id == 3 && !mq_pop(&q, &id));
    uint32_t s = 7u;
    for (int t = 0; t < 2000; t++) {
        mq_init(&q); uint16_t ref[MQ_CAP]; bool in[MQ_CAP] = { false };
        for (int op = 0; op < 200; op++) {
            s = s * 1664525u + 1013904223u; uint8_t k = (uint8_t)((s >> 8) % MQ_CAP); uint16_t p = (uint16_t)((s >> 16) % 1000u);
            switch ((s >> 4) % 3u) {
            case 0: CHECK(mq_add(&q, k, p) == !in[k]); if (!in[k]) { in[k] = true; ref[k] = p; } break;
            case 1: { bool ok = in[k] && p > ref[k]; CHECK(mq_raise(&q, k, p) == ok); if (ok) ref[k] = p; break; }
            default: { bool any = false; uint16_t best = 0; for (int j = 0; j < (int)MQ_CAP; j++) if (in[j] && (!any || ref[j] > best)) { best = ref[j]; any = true; }
                       CHECK(mq_pop(&q, &id) == any); if (any) { CHECK(in[id] && ref[id] == best); in[id] = false; } }
            }
        }
    }
    return check_report("P9.04");
}
