/* P1.04 — The stack budget from the call graph (§1.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
uint32_t worst_stack(const uint16_t *frame, uint8_t n, const uint8_t *from, const uint8_t *to, int m, uint16_t irq);

#endif
