/* P5.03 — sample answer. Try the problem first! */
#include "../P5.03_recent_pings/problem.h"

uint32_t recent_ping(ping_q_t *q, uint32_t t_ms)
{
    q->t[q->wr & 31u] = t_ms;                          /* at most 32 in the window: never full */
    q->wr++;
    while (q->wr != q->rd && (uint32_t)(t_ms - q->t[q->rd & 31u]) > 3000u)
        q->rd++;                                       /* too old: remove it from the front */
    return q->wr - q->rd;
}
