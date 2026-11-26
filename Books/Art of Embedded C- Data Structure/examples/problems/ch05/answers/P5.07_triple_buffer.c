/* P5.07 — sample answer. Try the problem first! */
#include "../P5.07_triple_buffer/problem.h"

void tb_dma_done(tb_t *t, uint8_t i)
{
    uint8_t nxt = (uint8_t)((i + 1u) % 3u);                     /* the buffer the DMA starts to write now */
    if (t->full_mask & (1u << nxt)) t->overruns++;              /* not released: its samples are overwritten */
    t->full_mask = (uint8_t)(t->full_mask | (1u << i));
}

bool tb_take(tb_t *t, uint8_t *i)
{
    uint8_t h = t->next;                                        /* the buffers come 0, 1, 2, 0, ...: take them in order */
    if ((t->full_mask & (1u << h)) == 0u) return false;
    t->next = (uint8_t)((h + 1u) % 3u);
    *i = h;
    return true;
}

void tb_release(tb_t *t, uint8_t i)
{
    /* on the target: a critical section around this read-modify-write (§5.5) */
    t->full_mask = (uint8_t)(t->full_mask & ~(1u << i));
}
