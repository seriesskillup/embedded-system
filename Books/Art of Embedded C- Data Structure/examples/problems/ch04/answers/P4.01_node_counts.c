/* P4.01 — sample answer. Try the problem first! */
#include "../P4.01_node_counts/problem.h"

void per_node(const volatile uint32_t *rx, uint32_t *last, uint32_t *out)
{
    for (int i = 0; i < NODES; i++) {
        uint32_t now = rx[i];                                     /* one load: the interrupt writes it whole */
        out[i] = now - last[i];                                   /* unsigned: right across 2^32 */
        last[i] = now;
    }
}
