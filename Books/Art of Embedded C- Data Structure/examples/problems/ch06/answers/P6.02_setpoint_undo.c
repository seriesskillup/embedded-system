/* P6.02 — sample answer. Try the problem first! */
#include "../P6.02_setpoint_undo/problem.h"

bool sp_push(sp_hist_t *h, int16_t sp)
{
    if (h->top == 16u) return false;
    int16_t below = (h->top == 0u) ? INT16_MAX : h->min[h->top - 1u];
    h->val[h->top] = sp;
    h->min[h->top] = (sp < below) ? sp : below;   /* the minimum of levels 0..top */
    h->top++;
    return true;
}

bool sp_pop(sp_hist_t *h, int16_t *sp)
{
    if (h->top == 0u) return false;
    *sp = h->val[--h->top];
    return true;
}

int16_t sp_min(const sp_hist_t *h)
{
    return (h->top == 0u) ? INT16_MAX : h->min[h->top - 1u];
}
