/* P6.02 — Undo the dry limits, and know the lowest one. Write your solution here (see README.md). */
#include "problem.h"

bool sp_push(sp_hist_t *h, int16_t sp) { (void)h; (void)sp; return false; }   /* your code */
bool sp_pop(sp_hist_t *h, int16_t *sp)   { (void)h; (void)sp; return false; }
int16_t sp_min(const sp_hist_t *h)       { (void)h; return 0; }
