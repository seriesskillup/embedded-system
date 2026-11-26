/* P11.03 — The driest and the wettest at once (§11.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define MM_N 64u
typedef struct { uint16_t lo[2u * MM_N], hi[2u * MM_N]; } mm_t;
void mm_init(mm_t *m);
void mm_set(mm_t *m, uint16_t i, uint16_t v);
void mm_range(const mm_t *m, uint16_t l, uint16_t r, uint16_t *lo, uint16_t *hi);

#endif
