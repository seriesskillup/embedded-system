/* P1.03 — Scratch memory with a mark (§1.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { uint8_t *base; size_t size, used, peak; } arena_t;
void   arena_init(arena_t *a, void *mem, size_t size);
void  *arena_alloc(arena_t *a, size_t n);
size_t arena_mark(const arena_t *a);
void   arena_release(arena_t *a, size_t mark);

#endif
