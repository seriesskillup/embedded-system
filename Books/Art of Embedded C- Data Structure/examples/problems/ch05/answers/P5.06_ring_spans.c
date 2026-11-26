/* P5.06 — sample answer. Try the problem first! */
#include "../P5.06_ring_spans/problem.h"

uint32_t rb_spans(const span_ring_t *r, spans_t *s)
{
    uint32_t rd = r->rd, cnt = r->wr - rd, slot = rd & (SP_N - 1u);
    uint32_t first = SP_N - slot;                                /* up to the end of the array */
    if (first > cnt) first = cnt;
    s->ptr[0] = &r->buf[slot];  s->len[0] = first;
    s->ptr[1] = r->buf;         s->len[1] = cnt - first;        /* the rest starts at slot 0 */
    if (s->len[1] == 0u) s->ptr[1] = NULL;
    return cnt;
}

void rb_consume(span_ring_t *r, uint32_t n)
{
    uint32_t rd = r->rd, cnt = r->wr - rd;
    if (n > cnt) n = cnt;
    r->rd = rd + n;                                              /* one store frees the whole block */
}
