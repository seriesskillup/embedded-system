/* P9.04 — sample answer. Try the problem first! */
#include "../P9.04_raise_priority/problem.h"

static void swap_at(mq_t *q, uint8_t a, uint8_t b)
{
    uint8_t i = q->id[a]; q->id[a] = q->id[b]; q->id[b] = i;
    uint16_t p = q->prio[a]; q->prio[a] = q->prio[b]; q->prio[b] = p;
    q->pos[q->id[a]] = a; q->pos[q->id[b]] = b;
}
static void up(mq_t *q, uint8_t i)
{
    while (i > 0u) { uint8_t p = (uint8_t)((i - 1u) / 2u); if (q->prio[i] <= q->prio[p]) return; swap_at(q, i, p); i = p; }
}
static void down(mq_t *q, uint8_t i)
{
    for (;;) { uint8_t l = (uint8_t)(2u * i + 1u), r = (uint8_t)(l + 1u), m = i;
        if (l < q->n && q->prio[l] > q->prio[m]) m = l;
        if (r < q->n && q->prio[r] > q->prio[m]) m = r;
        if (m == i) return;
        swap_at(q, i, m); i = m; }
}
void mq_init(mq_t *q) { q->n = 0; for (uint8_t i = 0; i < MQ_CAP; i++) q->pos[i] = NIL8; }
bool mq_add(mq_t *q, uint8_t id, uint16_t prio)
{
    if (q->n == MQ_CAP || id >= MQ_CAP || q->pos[id] != NIL8) return false;
    uint8_t i = q->n++; q->id[i] = id; q->prio[i] = prio; q->pos[id] = i;
    up(q, i);
    return true;
}
bool mq_raise(mq_t *q, uint8_t id, uint16_t prio)
{
    if (id >= MQ_CAP || q->pos[id] == NIL8 || prio <= q->prio[q->pos[id]]) return false;
    q->prio[q->pos[id]] = prio;
    up(q, q->pos[id]);                                  /* larger: it can only climb */
    return true;
}
bool mq_pop(mq_t *q, uint8_t *id)
{
    if (q->n == 0u) return false;
    *id = q->id[0]; q->pos[*id] = NIL8; q->n--;
    if (q->n) { q->id[0] = q->id[q->n]; q->prio[0] = q->prio[q->n]; q->pos[q->id[0]] = 0; down(q, 0); }
    return true;
}
