/* P1.04 — The stack budget from the call graph. Write your solution here (see README.md). */
#include "problem.h"

uint32_t worst_stack(const uint16_t *frame, uint8_t n, const uint8_t *from, const uint8_t *to, int m, uint16_t irq)
{
    (void)from; (void)to; (void)m;
    uint32_t s = irq;
    for (uint8_t i = 0; i < n; i++) s += frame[i];           /* your code: this adds every function, called or not */
    return s;
}
