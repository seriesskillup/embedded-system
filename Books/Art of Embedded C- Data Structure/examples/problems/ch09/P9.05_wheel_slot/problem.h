/* P9.05 — Where does a timer go in the wheel? (§9.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
void     wheel_place(uint32_t now, uint32_t delay, uint32_t slots, uint32_t log2, uint32_t *slot, uint32_t *rounds);
uint32_t wheel_fire_tick(uint32_t now, uint32_t slot, uint32_t rounds, uint32_t slots);
#endif
