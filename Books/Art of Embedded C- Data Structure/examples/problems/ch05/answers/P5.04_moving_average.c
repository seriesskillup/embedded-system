/* P5.04 — sample answer. Try the problem first! */
#include "../P5.04_moving_average/problem.h"

void ma_init(ma_t *m, uint8_t k)
{
    for (int i = 0; i < 64; i++) m->x[i] = 0;
    m->sum = 0; m->pos = 0; m->k = k;
}

q15_t ma_step(ma_t *m, q15_t in)
{
    uint8_t mask = (uint8_t)((1u << m->k) - 1u);
    m->sum += (int32_t)in - m->x[m->pos];                 /* add the new sample, subtract the one that leaves */
    m->x[m->pos] = in;
    m->pos = (uint8_t)((m->pos + 1u) & mask);
    return (q15_t)((m->sum + (1 << m->k >> 1)) >> m->k);  /* the mean, rounded: never outside the inputs' range */
}
