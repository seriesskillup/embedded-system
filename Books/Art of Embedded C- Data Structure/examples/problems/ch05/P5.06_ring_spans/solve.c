/* P5.06 — The waiting bytes in at most two pieces. Write your solution here (see README.md). */
#include "problem.h"

uint32_t rb_spans(const span_ring_t *r, spans_t *s)
{
    (void)r; s->ptr[0] = s->ptr[1] = NULL; s->len[0] = s->len[1] = 0;
    return 0;                                                 /* your code */
}

void rb_consume(span_ring_t *r, uint32_t n)
{
    (void)r; (void)n;                                         /* your code */
}
