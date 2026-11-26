/* P12.01 — The busiest node of the mesh (§12.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
uint8_t busiest(const uint32_t *row, uint8_t n, uint8_t *links);

#endif
