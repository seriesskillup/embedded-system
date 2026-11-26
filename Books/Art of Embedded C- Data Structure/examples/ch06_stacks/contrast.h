/* Chapter 6 — the weak versions of the design choices, kept to measure them. Not for use. */
#ifndef CONTRAST_H
#define CONTRAST_H
#include "stacks.h"
#ifdef __cplusplus
extern "C" {
#endif
/* §6.2 an undo stack that refuses the new entry when full */
typedef struct { undo_t buf[UNDO_N]; uint8_t top; uint32_t refused; } undo_fixed_t;
bool undo_fixed_push(undo_fixed_t *u, undo_t e);
bool undo_fixed_pop(undo_fixed_t *u, undo_t *e);
/* §6.3 search forward from every reading: O(n^2) on a drying log; cmp counts the comparisons */
void next_wetter_naive(const uint16_t *x, uint16_t n, uint16_t *wait, uint32_t *cmp);
/* §6.4 the recursive walk: one frame per level, no limit; max_depth reports how deep it went */
void menu_walk_rec(const menu_t *m, int depth, menu_visit_t visit, void *ctx, int *max_depth);
#ifdef __cplusplus
}
#endif
#endif
