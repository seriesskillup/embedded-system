/* P13.06 — sample answer. Try the problem first! */
#include "../P13.06_worst_pass/problem.h"

uint32_t worst_pass(const step_t *steps, size_t n, int *which)
{
    uint32_t always = 0, worst_due = 0; int w = -1;
    for (size_t i = 0; i < n; i++) {
        uint32_t c = steps[i].us_per_item * steps[i].max_items;
        if (steps[i].every) always += c;                                /* runs every pass, at its maximum */
        else if (w < 0 || c > worst_due) { worst_due = c; w = (int)i; } /* at most one due step per pass */
    }
    *which = w;
    return always + worst_due;
}
