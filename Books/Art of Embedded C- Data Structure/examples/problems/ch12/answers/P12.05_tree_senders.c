/* P12.05 — sample answer. Try the problem first! */
#include "../P12.05_tree_senders/problem.h"

uint32_t senders(const uint8_t *parent, uint8_t n, uint8_t *deepest)
{
    uint32_t s = 0; uint8_t best = 0;
    for (uint8_t v = 0; v < n; v++) {
        if (parent[v] != 0xFFu) s |= 1u << parent[v];             /* parent[v] forwards to v */
        uint8_t h = 0;
        for (uint8_t x = v; parent[x] != 0xFFu; x = parent[x]) h++;   /* climb to the root */
        if (h > best) best = h;
    }
    *deepest = best;
    return s;
}
