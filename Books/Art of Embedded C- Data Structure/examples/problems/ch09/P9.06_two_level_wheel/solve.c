/* P9.06 — A wheel of wheels. Write your solution here (see README.md). */
#include "problem.h"

void hw_init(hwheel_t *w) { w->now = 0; }   /* your code */
bool hw_add(hwheel_t *w, uint32_t delay, uint8_t id) { (void)w; (void)delay; (void)id; return false; }
size_t hw_tick(hwheel_t *w, uint8_t *fired, size_t cap) { (void)fired; (void)cap; w->now++; return 0; }
