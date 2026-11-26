/* Chapter 2 — Bit Sets (see bits.h). */
#include "bits.h"

/* ---- §2.1.3 ---- */
int popcount_kern(uint32_t x) { int c = 0; while (x) { x &= x - 1u; c++; } return c; }

int popcount_swar(uint32_t x)
{
    x = x - ((x >> 1) & 0x55555555u);                     /* 2-bit sums: 10 01 01 10 (2,1,1,2) */
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);     /* 4-bit sums: 0011 0011 (3,3) */
    x = (x + (x >> 4)) & 0x0F0F0F0Fu;                     /* 8-bit sums: 0000 0110 (6) */
    return (int)((x * 0x01010101u) >> 24);                /* add the 4 bytes into the top byte */
}

unsigned bit_index(uint32_t one_bit)                      /* the Cortex-M0+ has no CLZ and no RBIT */
{
    static const uint8_t pos[32] = { 0, 1, 28, 2, 29, 14, 24, 3, 30, 22, 20, 15, 25, 17, 4, 8,
                                     31, 27, 13, 23, 21, 19, 16, 7, 26, 12, 18, 6, 11, 5, 10, 9 };
    return pos[(uint32_t)(one_bit * 0x077CB531u) >> 27];  /* a de Bruijn sequence: each top 5 bits unique */
}

/* ---- §2.2 ---- */
size_t set_to_list(set32 s, uint8_t *out)
{
    size_t n = 0;
    while (s != 0u) {
        out[n++] = (uint8_t)bit_index(lowest_set(s));     /* the lowest 1 bit */
        s = clear_lowest(s);                              /* remove it */
    }
    return n;
}

/* ---- §2.3 ranges across words ---- */
typedef enum { OP_SET, OP_CLEAR, OP_COUNT } range_op_t;
static unsigned range_apply(uint32_t *w, unsigned a, unsigned n, range_op_t op)
{
    unsigned b = a + n, count = 0u;
    while (a < b) {
        unsigned word = a >> 5, bit = a & 31u;            /* which word, which first bit in it */
        unsigned take = 32u - bit;                        /* bits left in this word ... */
        if (take > b - a) take = b - a;                   /* ... but not past the end */
        uint32_t mask = (take == 32u) ? 0xFFFFFFFFu : ((1u << take) - 1u) << bit;   /* 1u << 32 is undefined */
        if (op == OP_SET)        w[word] |= mask;
        else if (op == OP_CLEAR) w[word] &= ~mask;
        else                     count += (unsigned)popcount_swar(w[word] & mask);
        a += take;
    }
    return count;
}
void     bs_set_range(uint32_t *w, unsigned first, unsigned n)   { (void)range_apply(w, first, n, OP_SET); }
void     bs_clear_range(uint32_t *w, unsigned first, unsigned n) { (void)range_apply(w, first, n, OP_CLEAR); }
unsigned bs_count_range(const uint32_t *w, unsigned first, unsigned n) { return range_apply((uint32_t *)w, first, n, OP_COUNT); }

/* the window is a ring of 64 bits: a range that wraps past bit 63 is split into two */
static unsigned ring_apply(uint32_t *w, unsigned first, unsigned n, range_op_t op)
{
    first &= WIN_BITS - 1u;
    if (n > WIN_BITS) n = WIN_BITS;
    if (first + n <= WIN_BITS) return range_apply(w, first, n, op);
    return range_apply(w, first, WIN_BITS - first, op) + range_apply(w, 0u, first + n - WIN_BITS, op);
}

/* ---- §2.3 the duplicate window ---- */
void seqwin_init(seqwin_t *w) { w->seen[0] = w->seen[1] = 0u; w->head = 0u; w->started = 0u; w->reject_run = 0u; }

static void start(seqwin_t *w, uint16_t seq)
{
    w->seen[0] = w->seen[1] = 0xFFFFFFFFu;                /* the numbers before the first packet are not lost */
    w->head = seq; w->started = 1u; w->reject_run = 0u;
}

seq_result_t seqwin_check(seqwin_t *w, uint16_t seq, uint32_t *lost, bool *resync)
{
    *resync = false;
    if (!w->started) { start(w, seq); return SEQ_NEW; }
    uint16_t ahead = (uint16_t)(seq - w->head);           /* wrap-safe distance, modulo 65 536 */
    if (ahead != 0u && ahead < 0x8000u) {                 /* newer than head: the window moves up */
        unsigned leave = ahead < WIN_BITS ? ahead : WIN_BITS;
        unsigned first = (uint16_t)(w->head + 1u);        /* = the oldest number of the window, mod 64 */
        *lost += ahead - ring_apply(w->seen, first, leave, OP_COUNT);   /* a 0 that leaves never arrived */
        (void)ring_apply(w->seen, first, leave, OP_CLEAR);              /* keep the rule: outside = 0 */
        bs_set(w->seen, seq & (WIN_BITS - 1u));
        w->head = seq; w->reject_run = 0u;
        return SEQ_NEW;
    }
    uint16_t behind = (uint16_t)(w->head - seq);
    if (behind < WIN_BITS && !bs_test(w->seen, seq & (WIN_BITS - 1u))) {   /* inside, not seen yet */
        bs_set(w->seen, seq & (WIN_BITS - 1u));
        w->reject_run = 0u;
        return SEQ_LATE;
    }
    if (++w->reject_run >= WIN_RESYNC) { start(w, seq); *resync = true; return SEQ_NEW; }   /* the node restarted */
    return behind < WIN_BITS ? SEQ_DUP : SEQ_OLD;
}

unsigned seqwin_holes(const seqwin_t *w)
{
    return w->started ? WIN_BITS - (unsigned)popcount_swar(w->seen[0]) - (unsigned)popcount_swar(w->seen[1]) : 0u;
}

/* ---- §2.4 event flags ---- */
void ev_post(volatile uint32_t *f, uint32_t bits) { CRIT_ENTER(); *f |= bits; CRIT_EXIT(); }

uint32_t ev_take_all(volatile uint32_t *f)
{
    CRIT_ENTER();
    uint32_t ev = *f;                                     /* copy ... */
    *f = 0u;                                              /* ... and clear, with no interrupt in between */
    CRIT_EXIT();
    return ev;
}

int ev_next(uint32_t *pending)
{
    if (*pending == 0u) return -1;
    uint32_t low = lowest_set(*pending);                  /* bit 0 has the highest priority */
    *pending &= ~low;
    return (int)bit_index(low);
}

/* ---- §2.5 every subset ---- */
uint32_t best_loads(const uint8_t *watt, const uint8_t *value, unsigned n, uint32_t limit_w)
{
    uint32_t best = 0u, best_value = 0u;
    for (uint32_t s = 0u; s < (1u << n); s++) {           /* s = 0 .. 2^n - 1: every subset once */
        uint32_t w = 0u, v = 0u;
        for (unsigned k = 0u; k < n; k++)
            if (s & (1u << k)) { w += watt[k]; v += value[k]; }   /* load k is on in this subset */
        if (w <= limit_w && v > best_value) { best = s; best_value = v; }
    }
    return best;
}
