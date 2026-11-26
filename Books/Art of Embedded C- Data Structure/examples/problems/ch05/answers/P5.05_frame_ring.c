/* P5.05 — sample answer. Try the problem first! */
#include "../P5.05_frame_ring/problem.h"

bool fr_put(frame_ring_t *r, const uint8_t *p, uint8_t n)
{
    uint32_t wr = r->wr;
    if (n == 0u || n > 32u || (uint32_t)n + 1u > FR_N - (wr - r->rd)) return false;   /* all or nothing */
    r->buf[wr & (FR_N - 1u)] = n;
    for (uint32_t i = 0; i < n; i++) r->buf[(wr + 1u + i) & (FR_N - 1u)] = p[i];
    r->wr = wr + n + 1u;                                         /* one publish, after the last byte */
    return true;
}

size_t fr_get(frame_ring_t *r, uint8_t *out, size_t cap)
{
    uint32_t rd = r->rd;
    if (r->wr == rd) return 0;
    uint8_t n = r->buf[rd & (FR_N - 1u)];
    if (n > cap) return 0;                                       /* leave it: the caller's buffer is too small */
    for (uint32_t i = 0; i < n; i++) out[i] = r->buf[(rd + 1u + i) & (FR_N - 1u)];
    r->rd = rd + n + 1u;                                         /* free the whole packet at once */
    return n;
}
