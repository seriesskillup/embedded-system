/* P12.01 — sample answer. Try the problem first! */
#include "../P12.01_busiest_node/problem.h"

static uint8_t pop(uint32_t x) { uint8_t c = 0; while (x) { x &= x - 1u; c++; } return c; }   /* one pass per set bit */

uint8_t busiest(const uint32_t *row, uint8_t n, uint8_t *links)
{
    uint8_t best = 0, bk = 0;
    for (uint8_t i = 0; i < n; i++) {
        uint8_t c = pop(row[i]);
        if (c > bk) { bk = c; best = i; }                         /* strictly more: the lowest number wins a tie */
    }
    *links = bk;
    return best;
}
