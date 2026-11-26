/* Chapter 5 — the weak versions (see contrast.h). */
#include "contrast.h"

void rbc_init(ringc_t *r) { r->head = r->tail = 0u; r->count = 0u; }
bool rbc_put(ringc_t *r, uint8_t b)
{
    if (r->count == RB_N) return false;
    r->buf[r->head] = b; r->head = (r->head + 1u) & (RB_N - 1u);
    r->count++;                                           /* read-modify-write: the interrupt's side */
    return true;
}
bool rbc_get(ringc_t *r, uint8_t *b, void (*irq_hook)(void))
{
    if (r->count == 0u) return false;
    *b = r->buf[r->tail]; r->tail = (r->tail + 1u) & (RB_N - 1u);
    uint32_t cnt = r->count;                              /* 1. read */
    if (irq_hook) irq_hook();                             /*    the interrupt comes here and does count++ */
    r->count = cnt - 1u;                                  /* 2. write: the interrupt's +1 is lost */
    return true;
}

void ri_init(ringi_t *r) { r->head = r->tail = 0u; }
bool ri_put(ringi_t *r, uint8_t b)
{
    uint8_t h = r->head, nh = (uint8_t)((h + 1u) & (RB_N - 1u));
    if (nh == r->tail) return false;                      /* one slot stays empty: full at RB_N - 1 */
    r->buf[h] = b; r->head = nh;
    return true;
}
bool ri_get(ringi_t *r, uint8_t *b)
{
    uint8_t t = r->tail;
    if (t == r->head) return false;
    *b = r->buf[t]; r->tail = (uint8_t)((t + 1u) & (RB_N - 1u));
    return true;
}

bool ev_get_nocrit(evlog_t *l, ev_t *e, void (*irq_hook)(void))
{
    uint32_t rd = l->rd;                                  /* 1. read rd */
    if (l->wr == rd) return false;
    if (irq_hook) irq_hook();                             /*    the interrupt overwrites the oldest: slot rd */
    *e = l->buf[rd & (EV_N - 1u)];                        /* 2. this slot now holds the NEWEST record */
    l->rd = rd + 1u;                                      /* 3. and the interrupt's move of rd is undone */
    return true;
}

void cq_init(cq_t *q) { q->head = q->tail = q->count = 0u; }
bool cq_put(cq_t *q, uint8_t b)
{
    if (q->count == SQ_N) return false;
    q->buf[q->head] = b; q->head = (q->head + 1u) & (SQ_N - 1u);
    q->count++;
    return true;
}
bool cq_get(cq_t *q, uint8_t *b)
{
    if (q->count == 0u) return false;
    *b = q->buf[q->tail]; q->tail = (q->tail + 1u) & (SQ_N - 1u);
    q->count--;
    return true;
}
