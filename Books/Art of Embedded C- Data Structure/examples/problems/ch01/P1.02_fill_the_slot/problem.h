/* P1.02 — Two packets that fill the slot (§1.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pair_for(const uint16_t *len, size_t n, uint32_t space, size_t *i, size_t *j);

#endif
