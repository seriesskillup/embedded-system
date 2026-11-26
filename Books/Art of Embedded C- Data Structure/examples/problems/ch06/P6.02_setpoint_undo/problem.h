/* P6.02 — Undo the dry limits, and know the lowest one (§6.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { int16_t val[16], min[16]; uint8_t top; } sp_hist_t;   /* start with top = 0 */
bool    sp_push(sp_hist_t *h, int16_t sp);
bool    sp_pop(sp_hist_t *h, int16_t *sp);
int16_t sp_min(const sp_hist_t *h);

#endif
