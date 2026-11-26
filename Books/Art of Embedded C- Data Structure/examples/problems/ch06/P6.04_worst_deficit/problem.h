/* P6.04 — The worst sustained water deficit (§6.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
uint32_t worst_deficit(const uint16_t *d, uint16_t n, uint16_t *stack);

#endif
