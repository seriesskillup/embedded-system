/* P12.06 — The cheapest route to the gateway. Write your solution here (see README.md). */
#include "problem.h"

void routes(const uint8_t cost[17][17], uint8_t n, uint8_t src, uint16_t *dist, uint8_t *prev)
{
    (void)cost; (void)src;
    for (uint8_t v = 0; v < n; v++) { dist[v] = 0xFFFFu; prev[v] = 0xFFu; }   /* your code */
}
