/* P4.06 — The longest time with interrupts off. Write your solution here (see README.md). */
#include "problem.h"

uint32_t longest_off(const trace_t *ev, int n, uint32_t *worst_latency)
{
    uint32_t best = 0;
    for (int i = 0; i + 1 < n; i++)                           /* your code: is every pair a section? */
        if (ev[i].kind == EV_ENTER && ev[i + 1].kind == EV_EXIT && ev[i + 1].cycle - ev[i].cycle > best)
            best = ev[i + 1].cycle - ev[i].cycle;
    *worst_latency = best + 15u;
    return best;
}
