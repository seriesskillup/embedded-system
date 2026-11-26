/* Chapter 11 — Trees for Statistics: implementations (see stats.h). */
#include "stats.h"

/* ---------------------------------------------------------------- §11.1.3 histogram */
uint16_t hist_percentile(const uint32_t *hist, uint16_t bins, uint32_t total, uint32_t pct)
{
    uint32_t need = (total * pct + 99u) / 100u;                  /* the rank of the wanted value, rounded up */
    if (need == 0u) need = 1u;
    uint32_t run = 0;
    for (uint16_t b = 0; b < bins; b++) { run += hist[b]; if (run >= need) return b; }
    return (uint16_t)(bins - 1u);
}

/* ---------------------------------------------------------------- §11.2 Fenwick tree */
void fen_init(fenwick_t *f) { for (uint32_t i = 0; i <= FEN_N; i++) f->t[i] = 0u; }

void fen_add(fenwick_t *f, uint16_t i, int32_t delta)
{
    for (uint32_t j = (uint32_t)i + 1u; j <= FEN_N; j += j & (0u - j))   /* add the lowest set bit */
        f->t[j] = (uint32_t)((int32_t)f->t[j] + delta);
}

uint32_t fen_prefix(const fenwick_t *f, uint16_t i)
{
    uint32_t s = 0;
    for (uint32_t j = i; j > 0u; j &= j - 1u) s += f->t[j];                /* remove the lowest set bit */
    return s;
}

uint16_t fen_find(const fenwick_t *f, uint32_t k)
{
    uint32_t pos = 0;
    for (uint32_t step = FEN_N; step > 0u; step >>= 1) {                    /* FEN_N is a power of 2 */
        if (pos + step <= FEN_N && f->t[pos + step] < k) { pos += step; k -= f->t[pos]; }
    }
    return (uint16_t)pos;                                                    /* 0-based bin */
}

/* ---------------------------------------------------------------- §11.3 segment tree */
static uint16_t min2(uint16_t a, uint16_t b) { return a < b ? a : b; }

void seg_init(segmin_t *s) { for (uint32_t i = 0; i < 2u * SEG_N; i++) s->t[i] = SEG_NONE; }

void seg_build(segmin_t *s, const uint16_t *x)
{
    for (uint32_t i = 0; i < SEG_N; i++) s->t[SEG_N + i] = x[i];
    for (uint32_t i = SEG_N - 1u; i > 0u; i--) s->t[i] = min2(s->t[2u * i], s->t[2u * i + 1u]);
}

void seg_set(segmin_t *s, uint16_t i, uint16_t v)
{
    uint32_t p = SEG_N + i;
    s->t[p] = v;
    for (p >>= 1; p > 0u; p >>= 1) s->t[p] = min2(s->t[2u * p], s->t[2u * p + 1u]);   /* the parents, up to t[1] */
}

uint16_t seg_min(const segmin_t *s, uint16_t l, uint16_t r)
{
    uint16_t m = SEG_NONE;
    for (uint32_t a = SEG_N + l, b = SEG_N + r; a < b; a >>= 1, b >>= 1) {  /* walk up from both ends */
        if (a & 1u) m = min2(m, s->t[a++]);                                 /* a is a right child: take it */
        if (b & 1u) m = min2(m, s->t[--b]);                                 /* b is a right child: take its left */
    }
    return m;
}
