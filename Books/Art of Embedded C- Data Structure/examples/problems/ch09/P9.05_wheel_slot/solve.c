/* P9.05 — Where does a timer go in the wheel?. Write your solution here (see README.md). */
#include "problem.h"

void wheel_place(uint32_t now, uint32_t delay, uint32_t slots, uint32_t log2, uint32_t *slot, uint32_t *rounds) { (void)log2; *slot = (now + delay) % slots; *rounds = delay / slots; }   /* your code */
uint32_t wheel_fire_tick(uint32_t now, uint32_t slot, uint32_t rounds, uint32_t slots) { (void)slot; return now + rounds * slots; }
