/* Chapter 5 — Ring Buffers and Queues (see rings.h). */
#include "rings.h"

/* ---- §5.2 the byte ring ---- */
void rb_init(ring_t *r) { r->wr = 0u; r->rd = 0u; }

bool rb_put(ring_t *r, uint8_t b)                         /* called by the receive interrupt only */
{
    uint32_t wr = r->wr;
    if (wr - r->rd == RB_N) return false;                 /* full: drop the new byte; the caller counts it */
    r->buf[wr & (RB_N - 1u)] = b;                         /* 1. the data */
    atomic_signal_fence(memory_order_release);            /*    keep step 1 before step 2 */
    r->wr = wr + 1u;                                      /* 2. publish: one 32-bit store */
    return true;
}

bool rb_get(ring_t *r, uint8_t *b)                        /* called by the main loop only */
{
    uint32_t rd = r->rd;
    if (r->wr == rd) return false;                        /* empty */
    atomic_signal_fence(memory_order_acquire);            /* read the data only after reading wr */
    *b = r->buf[rd & (RB_N - 1u)];                        /* 1. the data */
    atomic_signal_fence(memory_order_release);            /*    finish step 1 first */
    r->rd = rd + 1u;                                      /* 2. free the slot */
    return true;
}

/* ---- §5.3 the event log ---- */
void ev_init(evlog_t *l, ev_policy_t policy) { l->wr = 0u; l->rd = 0u; l->lost = 0u; l->policy = policy; }

bool ev_put(evlog_t *l, const ev_t *e)
{
    bool ok = true;
    CRIT_ENTER();                                         /* OVERWRITE changes rd too: rd has two writers */
    uint32_t wr = l->wr;
    if (wr - l->rd == EV_N) {                             /* full: apply the policy */
        l->lost++;
        if (l->policy == EV_DROP_NEW) ok = false;
        else l->rd = l->rd + 1u;                          /* the oldest record goes */
    }
    if (ok) { l->buf[wr & (EV_N - 1u)] = *e; l->wr = wr + 1u; }
    CRIT_EXIT();
    return ok;
}

bool ev_get(evlog_t *l, ev_t *e)
{
    bool ok = false;
    CRIT_ENTER();                                         /* a put may move rd in the middle of a get */
    uint32_t rd = l->rd;
    if (l->wr != rd) { *e = l->buf[rd & (EV_N - 1u)]; l->rd = rd + 1u; ok = true; }
    CRIT_EXIT();
    return ok;
}

size_t ev_newest(const evlog_t *l, size_t k, ev_t *out)
{
    CRIT_ENTER();
    uint32_t wr = l->wr, n = wr - l->rd;
    if (k > n) k = n;
    for (size_t i = 0; i < k; i++) out[i] = l->buf[(wr - (uint32_t)k + (uint32_t)i) & (EV_N - 1u)];
    CRIT_EXIT();
    return k;
}

/* ---- §5.4 the ring with C11 release and acquire ---- */
void sq_init(spsc_t *q) { atomic_init(&q->wr, 0u); atomic_init(&q->rd, 0u); }

bool sq_put(spsc_t *q, uint8_t b)
{
    uint32_t wr = atomic_load_explicit(&q->wr, memory_order_relaxed);   /* our own counter */
    uint32_t rd = atomic_load_explicit(&q->rd, memory_order_acquire);   /* the slot was read before rd moved */
    if (wr - rd == SQ_N) return false;
    q->buf[wr & (SQ_N - 1u)] = b;                                       /* 1. the data */
    atomic_store_explicit(&q->wr, wr + 1u, memory_order_release);       /* 2. then publish it */
    return true;
}

bool sq_get(spsc_t *q, uint8_t *b)
{
    uint32_t rd = atomic_load_explicit(&q->rd, memory_order_relaxed);
    uint32_t wr = atomic_load_explicit(&q->wr, memory_order_acquire);   /* see the data written before wr */
    if (wr == rd) return false;
    *b = q->buf[rd & (SQ_N - 1u)];                                      /* 1. read the data */
    atomic_store_explicit(&q->rd, rd + 1u, memory_order_release);       /* 2. then free the slot */
    return true;
}

uint32_t sq_put_block(spsc_t *q, const uint8_t *src, uint32_t n)
{
    uint32_t wr = atomic_load_explicit(&q->wr, memory_order_relaxed);
    uint32_t rd = atomic_load_explicit(&q->rd, memory_order_acquire);
    uint32_t room = SQ_N - (wr - rd);
    if (n > room) n = room;
    for (uint32_t i = 0; i < n; i++) q->buf[(wr + i) & (SQ_N - 1u)] = src[i];
    atomic_store_explicit(&q->wr, wr + n, memory_order_release);        /* one publish for the whole block */
    return n;
}

uint32_t sq_get_block(spsc_t *q, uint8_t *dst, uint32_t n)
{
    uint32_t rd = atomic_load_explicit(&q->rd, memory_order_relaxed);
    uint32_t wr = atomic_load_explicit(&q->wr, memory_order_acquire);
    if (n > wr - rd) n = wr - rd;
    for (uint32_t i = 0; i < n; i++) dst[i] = q->buf[(rd + i) & (SQ_N - 1u)];
    atomic_store_explicit(&q->rd, rd + n, memory_order_release);
    return n;
}

/* ---- §5.5 ping-pong ---- */
void pp_init(pingpong_t *p, uint8_t *buf, uint16_t half)
{
    p->buf = buf; p->half = half; p->ready_mask = 0u; p->overruns = 0u; p->next = 0u;
}

void pp_dma_half_done(pingpong_t *p, uint8_t half)        /* interrupt context */
{
    /* the DMA has filled 'half' and now writes the OTHER half: if the CPU still holds it, it is being overwritten */
    if (p->ready_mask & (1u << (half ^ 1u))) p->overruns++;
    p->ready_mask = (uint8_t)(p->ready_mask | (1u << half));
}

bool pp_take(pingpong_t *p, const uint8_t **data, uint8_t *half)
{
    uint8_t h = p->next;                                  /* the halves come A, B, A, ... */
    if ((p->ready_mask & (1u << h)) == 0u) return false;
    p->next = (uint8_t)(h ^ 1u);
    *half = h;  *data = &p->buf[(size_t)h * p->half];
    return true;
}

void pp_release(pingpong_t *p, uint8_t half)              /* a read-modify-write shared with the interrupt */
{
    CRIT_ENTER();
    p->ready_mask = (uint8_t)(p->ready_mask & ~(1u << half));
    CRIT_EXIT();
}
