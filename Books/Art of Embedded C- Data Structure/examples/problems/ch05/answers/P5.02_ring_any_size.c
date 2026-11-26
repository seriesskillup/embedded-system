/* P5.02 — sample answer. Try the problem first! */
#include "../P5.02_ring_any_size/problem.h"

static uint8_t step(uint8_t i) { i++; return (i == 10u) ? 0u : i; }   /* compare and reset: no divide */

bool cq_put(cq_t *q, int16_t v)
{
    if (q->count == 10u) return false;              /* full: drop the new reading */
    q->buf[q->head] = v;
    q->head = step(q->head);
    q->count++;
    return true;
}

bool cq_get(cq_t *q, int16_t *v)
{
    if (q->count == 0u) return false;
    *v = q->buf[q->tail];
    q->tail = step(q->tail);
    q->count--;
    return true;
}

uint8_t cq_count(const cq_t *q) { return q->count; }
