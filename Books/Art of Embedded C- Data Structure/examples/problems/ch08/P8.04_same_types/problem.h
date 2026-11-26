/* P8.04 — Did the gateway lose a packet? (§8.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool same_types(const uint8_t *a, size_t na, const uint8_t *b, size_t nb);

#endif
