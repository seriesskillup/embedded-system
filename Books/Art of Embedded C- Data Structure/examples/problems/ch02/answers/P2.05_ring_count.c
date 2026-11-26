/* P2.05 — sample answer. Try the problem first! */
#include "../P2.05_ring_count/problem.h"

static unsigned popcount(uint32_t x)
{
    x = x - ((x >> 1) & 0x55555555u);
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
    x = (x + (x >> 4)) & 0x0F0F0F0Fu;
    return (unsigned)((x * 0x01010101u) >> 24);
}

static unsigned plain(const uint32_t *w, unsigned a, unsigned n)   /* bits a .. a+n-1, no wrap */
{
    unsigned b = a + n, c = 0;
    while (a < b) {
        unsigned bit = a & 31u, take = 32u - bit;
        if (take > b - a) take = b - a;
        uint32_t mask = (take == 32u) ? 0xFFFFFFFFu : ((1u << take) - 1u) << bit;
        c += popcount(w[a >> 5] & mask);
        a += take;
    }
    return c;
}

unsigned ring_count(const uint32_t seen[8], unsigned first, unsigned n)
{
    if (n > 256u) n = 256u;
    first &= 255u;
    if (first + n <= 256u) return plain(seen, first, n);
    return plain(seen, first, 256u - first) + plain(seen, 0u, first + n - 256u);   /* split at the wrap */
}
