/* P11.03 — sample answer. Try the problem first! */
#include "../P11.03_driest_wettest/problem.h"

void mm_init(mm_t *m)
{
    for (uint32_t i = 0; i < 2u * MM_N; i++) { m->lo[i] = 0xFFFFu; m->hi[i] = 0u; }
}

void mm_set(mm_t *m, uint16_t i, uint16_t v)
{
    uint32_t p = MM_N + i;
    m->lo[p] = m->hi[p] = v;
    for (p >>= 1; p > 0u; p >>= 1) {                                   /* the parents keep both answers */
        uint16_t a = m->lo[2u * p], b = m->lo[2u * p + 1u], c = m->hi[2u * p], d = m->hi[2u * p + 1u];
        m->lo[p] = a < b ? a : b;
        m->hi[p] = c > d ? c : d;
    }
}

void mm_range(const mm_t *m, uint16_t l, uint16_t r, uint16_t *lo, uint16_t *hi)
{
    uint16_t a = 0xFFFFu, b = 0u;
    for (uint32_t x = MM_N + l, y = MM_N + r; x < y; x >>= 1, y >>= 1) {   /* the walk of seg_min (§11.3) */
        if (x & 1u) { if (m->lo[x] < a) a = m->lo[x]; if (m->hi[x] > b) b = m->hi[x]; x++; }
        if (y & 1u) { y--; if (m->lo[y] < a) a = m->lo[y]; if (m->hi[y] > b) b = m->hi[y]; }
    }
    *lo = a; *hi = b;
}
