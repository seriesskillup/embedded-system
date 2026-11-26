/* P1.03 — Scratch memory with a mark. Write your solution here (see README.md). */
#include "problem.h"

void arena_init(arena_t *a, void *mem, size_t size) { a->base = (uint8_t *)mem; a->size = size; a->used = 0; a->peak = 0; }

void *arena_alloc(arena_t *a, size_t n)
{
    (void)a; (void)n;
    return NULL;                                              /* your code */
}

size_t arena_mark(const arena_t *a) { (void)a; return 0; }     /* your code */

void arena_release(arena_t *a, size_t mark) { (void)a; (void)mark; }   /* your code */
