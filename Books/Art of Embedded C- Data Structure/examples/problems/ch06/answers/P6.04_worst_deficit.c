/* P6.04 — sample answer. Try the problem first! */
#include "../P6.04_worst_deficit/problem.h"

uint32_t worst_deficit(const uint16_t *d, uint16_t n, uint16_t *stack)
{
    uint32_t best = 0;
    uint16_t top = 0;                                            /* indices; their deficits rise upward */
    for (uint32_t i = 0; i <= n; i++) {
        uint16_t cur = (i < n) ? d[i] : 0u;                      /* the sentinel 0 empties the stack */
        while (top > 0u && d[stack[top - 1u]] >= cur) {
            uint16_t j = stack[--top];                           /* i: the first smaller hour to the right of j */
            uint32_t left = (top > 0u) ? (uint32_t)stack[top - 1u] + 1u : 0u;   /* the new top: first smaller to the left */
            uint32_t v = (uint32_t)d[j] * (i - left);
            if (v > best) best = v;
        }
        if (i < n) stack[top++] = (uint16_t)i;
    }
    return best;
}
