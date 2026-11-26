/* Chapter 6 — the weak versions (see contrast.h). */
#include "contrast.h"

bool undo_fixed_push(undo_fixed_t *u, undo_t e)
{
    if (u->top == UNDO_N) { u->refused++; return false; }   /* full: the new change cannot be undone */
    u->buf[u->top++] = e;
    return true;
}
bool undo_fixed_pop(undo_fixed_t *u, undo_t *e)
{
    if (u->top == 0u) return false;
    *e = u->buf[--u->top];
    return true;
}

void next_wetter_naive(const uint16_t *x, uint16_t n, uint16_t *wait, uint32_t *cmp)
{
    uint32_t c = 0;
    for (uint16_t i = 0; i < n; i++) {
        wait[i] = 0u;
        for (uint16_t j = (uint16_t)(i + 1u); j < n; j++) { c++; if (x[j] > x[i]) { wait[i] = (uint16_t)(j - i); break; } }
    }
    if (cmp) *cmp = c;
}

void menu_walk_rec(const menu_t *m, int depth, menu_visit_t visit, void *ctx, int *max_depth)
{
    for (; m != NULL; m = m->next) {
        if (depth > *max_depth) *max_depth = depth;
        visit(m, NULL, depth, ctx);
        menu_walk_rec(m->child, depth + 1, visit, ctx, max_depth);
    }
}
