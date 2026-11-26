/* P5.01 — sample answer. Try the problem first! */
#include "../P5.01_ring_buffer/problem.h"

bool rb_put(rb_t *r, uint8_t b)
{
    if (r->wr - r->rd == RB_N) return false;     /* full */
    r->buf[r->wr & (RB_N - 1u)] = b;
    r->wr++;
    return true;
}

bool rb_get(rb_t *r, uint8_t *b)
{
    if (r->wr == r->rd) return false;            /* empty */
    *b = r->buf[r->rd & (RB_N - 1u)];
    r->rd++;
    return true;
}

uint32_t rb_count(const rb_t *r)
{
    return r->wr - r->rd;                        /* correct across the wrap */
}
