/* P9.05 — sample answer. Try the problem first! */
#include "../P9.05_wheel_slot/problem.h"

void wheel_place(uint32_t now, uint32_t delay, uint32_t slots, uint32_t log2, uint32_t *slot, uint32_t *rounds)
{
    *slot = (now + delay) & (slots - 1u);            /* where the pointer is after delay ticks */
    *rounds = (delay - 1u) >> log2;                  /* the visits of that slot it must skip */
}

uint32_t wheel_fire_tick(uint32_t now, uint32_t slot, uint32_t rounds, uint32_t slots)
{
    uint32_t first = ((slot - now - 1u) & (slots - 1u)) + 1u;   /* the next visit, 1 .. slots ticks away */
    return now + first + rounds * slots;
}
