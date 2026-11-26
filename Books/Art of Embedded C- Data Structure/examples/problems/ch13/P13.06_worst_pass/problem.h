/* P13.06 — The worst pass of the main loop (§13.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { const char *name; uint32_t us_per_item, max_items; bool every; } step_t;
uint32_t worst_pass(const step_t *steps, size_t n, int *which);

#endif
