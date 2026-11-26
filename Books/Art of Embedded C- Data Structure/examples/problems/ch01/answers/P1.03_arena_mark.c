/* P1.03 — sample answer. Try the problem first! */
#include "../P1.03_arena_mark/problem.h"

void arena_init(arena_t *a, void *mem, size_t size) { a->base = (uint8_t *)mem; a->size = size; a->used = 0; a->peak = 0; }

void *arena_alloc(arena_t *a, size_t n)
{
    size_t at = (a->used + 3u) & ~(size_t)3u;                    /* aligned to 4 */
    if (at > a->size || n > a->size - at) return NULL;
    a->used = at + n;
    if (a->used > a->peak) a->peak = a->used;
    return a->base + at;
}

size_t arena_mark(const arena_t *a) { return a->used; }

void arena_release(arena_t *a, size_t mark) { if (mark <= a->used) a->used = mark; }   /* everything after the mark */
