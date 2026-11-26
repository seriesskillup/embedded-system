/* P2.05 — Count the numbers received in a range that wraps (§2.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
unsigned ring_count(const uint32_t seen[8], unsigned first, unsigned n);

#endif
