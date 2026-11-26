/* P4.01 — Packets per node since the last report (§4.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define NODES 16
void per_node(const volatile uint32_t *rx, uint32_t *last, uint32_t *out);

#endif
