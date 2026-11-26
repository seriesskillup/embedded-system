/* P5.08 — A half that ends early: the idle line. Write your solution here (see README.md). */
#include "problem.h"

void ipp_init(idle_pp_t *p, uint16_t half) { p->half = half; p->len[0] = p->len[1] = 0; p->ready_mask = 0; p->overruns = 0; p->next = 0; }

void ipp_done(idle_pp_t *p, uint8_t h, uint16_t n)
{
    (void)p; (void)h; (void)n;                                /* your code */
}

uint16_t ipp_take(idle_pp_t *p, uint8_t *h)
{
    (void)p; (void)h;
    return 0;                                                 /* your code */
}

void ipp_release(idle_pp_t *p, uint8_t h)
{
    (void)p; (void)h;                                         /* your code */
}
