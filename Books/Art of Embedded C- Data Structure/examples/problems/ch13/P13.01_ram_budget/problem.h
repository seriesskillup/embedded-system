/* P13.01 — Does it fit? The RAM budget of the parts (§13.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { const char *name; uint32_t bytes; } part_t;
int32_t budget(const part_t *parts, size_t n, uint32_t ram, uint32_t reserve_pct, size_t *worst);

#endif
