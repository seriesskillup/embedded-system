/* P5.08 — sample answer. Try the problem first! */
#include "../P5.08_idle_halves/problem.h"

void ipp_init(idle_pp_t *p, uint16_t half) { p->half = half; p->len[0] = p->len[1] = 0; p->ready_mask = 0; p->overruns = 0; p->next = 0; }

void ipp_done(idle_pp_t *p, uint8_t h, uint16_t n)                /* interrupt context */
{
    if (p->ready_mask & (1u << (h ^ 1u))) p->overruns++;          /* the DMA goes on in a half still in use */
    p->len[h] = n;                                               /* the length first, then the mark */
    p->ready_mask = (uint8_t)(p->ready_mask | (1u << h));
}

uint16_t ipp_take(idle_pp_t *p, uint8_t *h)
{
    uint8_t k = p->next;
    if ((p->ready_mask & (1u << k)) == 0u) return 0;
    p->next = (uint8_t)(k ^ 1u);
    *h = k;
    return p->len[k];
}

void ipp_release(idle_pp_t *p, uint8_t h)                         /* on the target: inside a critical section */
{
    p->ready_mask = (uint8_t)(p->ready_mask & ~(1u << h));
}
