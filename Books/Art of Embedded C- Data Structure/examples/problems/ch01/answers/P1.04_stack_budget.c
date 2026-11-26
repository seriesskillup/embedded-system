/* P1.04 — sample answer. Try the problem first! */
#include "../P1.04_stack_budget/problem.h"

uint32_t worst_stack(const uint16_t *frame, uint8_t n, const uint8_t *from, const uint8_t *to, int m, uint16_t irq)
{
    uint32_t deep[64]; uint8_t calls_left[64], order[64], head = 0, tail = 0;
    for (uint8_t i = 0; i < n; i++) { deep[i] = frame[i]; calls_left[i] = 0; }
    for (int k = 0; k < m; k++) calls_left[from[k]]++;               /* how many callees each still waits for */
    for (uint8_t i = 0; i < n; i++) if (calls_left[i] == 0u) order[tail++] = i;   /* the leaves first */
    while (head < tail) {
        uint8_t v = order[head++];                                   /* deep[v] is final: all its callees are done */
        for (int k = 0; k < m; k++) if (to[k] == v) {
            uint8_t c = from[k];
            if (frame[c] + deep[v] > deep[c]) deep[c] = frame[c] + deep[v];
            if (--calls_left[c] == 0u) order[tail++] = c;
        }
    }
    return deep[0] + irq;
}
