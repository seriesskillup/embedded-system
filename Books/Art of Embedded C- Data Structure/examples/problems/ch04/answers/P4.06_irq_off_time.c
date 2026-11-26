/* P4.06 — sample answer. Try the problem first! */
#include "../P4.06_irq_off_time/problem.h"

uint32_t longest_off(const trace_t *ev, int n, uint32_t *worst_latency)
{
    uint32_t best = 0, start = 0; int depth = 0;
    for (int i = 0; i < n; i++) {
        if (ev[i].kind == EV_ENTER) { if (depth++ == 0) start = ev[i].cycle; }     /* interrupts go off */
        else if (--depth == 0) {                                                    /* the outermost exit */
            uint32_t d = ev[i].cycle - start;                                       /* unsigned: right across the wrap */
            if (d > best) best = d;
        }
    }
    *worst_latency = best + 15u;
    return best;
}
