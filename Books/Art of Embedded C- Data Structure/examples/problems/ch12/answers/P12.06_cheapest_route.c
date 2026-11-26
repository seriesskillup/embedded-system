/* P12.06 — sample answer. Try the problem first! */
#include "../P12.06_cheapest_route/problem.h"

void routes(const uint8_t cost[17][17], uint8_t n, uint8_t src, uint16_t *dist, uint8_t *prev)
{
    uint32_t done = 0;
    for (uint8_t v = 0; v < n; v++) { dist[v] = 0xFFFFu; prev[v] = 0xFFu; }
    dist[src] = 0;
    for (uint8_t round = 0; round < n; round++) {
        uint8_t u = 0xFFu;
        for (uint8_t v = 0; v < n; v++)                           /* the nearest unfinished vertex: a scan */
            if (!(done >> v & 1u) && dist[v] != 0xFFFFu && (u == 0xFFu || dist[v] < dist[u])) u = v;
        if (u == 0xFFu) break;                                    /* the rest is unreachable */
        done |= 1u << u;
        for (uint8_t v = 0; v < n; v++)
            if (cost[u][v] && !(done >> v & 1u) && dist[u] + cost[u][v] < dist[v]) {
                dist[v] = (uint16_t)(dist[u] + cost[u][v]); prev[v] = u;
            }
    }
}
