/* P9.06 — sample answer. Try the problem first! */
#include "../P9.06_two_level_wheel/problem.h"

#define NILH 0xFFu
static void link_into(hwheel_t *w, uint8_t *head, uint8_t k) { w->e[k].next = *head; *head = k; }

static void place(hwheel_t *w, uint8_t k)
{
    uint32_t end = w->e[k].end;
    if ((end >> 3) == (w->now >> 3)) link_into(w, &w->fine[end & 7u], k);    /* within this fine turn */
    else link_into(w, &w->coarse[(end >> 3) & 7u], k);                                       /* a later turn */
}

void hw_init(hwheel_t *w)
{
    for (int s = 0; s < 8; s++) w->fine[s] = w->coarse[s] = NILH;
    for (uint8_t i = 0; i < 32u; i++) w->e[i].next = (uint8_t)(i + 1u < 32u ? i + 1u : NILH);
    w->free_head = 0; w->now = 0;
}

bool hw_add(hwheel_t *w, uint32_t delay, uint8_t id)
{
    if (delay == 0u || delay > 63u || w->free_head == NILH) return false;
    uint8_t k = w->free_head; w->free_head = w->e[k].next;
    w->e[k].end = w->now + delay; w->e[k].id = id;
    place(w, k);
    return true;
}

size_t hw_tick(hwheel_t *w, uint8_t *fired, size_t cap)
{
    w->now++;
    if ((w->now & 7u) == 0u) {                                  /* a new fine turn: cascade one coarse slot down */
        uint8_t k = w->coarse[(w->now >> 3) & 7u]; w->coarse[(w->now >> 3) & 7u] = NILH;
        while (k != NILH) { uint8_t nx = w->e[k].next; place(w, k); k = nx; }
    }
    size_t n = 0; uint8_t k = w->fine[w->now & 7u]; w->fine[w->now & 7u] = NILH;
    while (k != NILH) {                                         /* everything in this fine slot ends now */
        uint8_t nx = w->e[k].next;
        if (n < cap) fired[n] = w->e[k].id;
        n++;
        w->e[k].next = w->free_head; w->free_head = k;
        k = nx;
    }
    return n;
}
