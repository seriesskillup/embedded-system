/* Chapter 9 — implementations (see heap.h). */
#include "heap.h"

/* ---------------------------------------------------------------- 9.2 heap */
static void sift_up(tmr_t *a, uint8_t i)
{
    while (i > 0u) {
        uint8_t p = (uint8_t)((i - 1u) / 2u);
        if (!tmr_before(a[i].deadline, a[p].deadline)) break;
        tmr_t t = a[i]; a[i] = a[p]; a[p] = t;
        i = p;
    }
}

static void sift_down(tmr_t *a, uint8_t n, uint8_t i)
{
    for (;;) {
        uint8_t l = (uint8_t)(2u * i + 1u), r = (uint8_t)(l + 1u), m = i;
        if (l < n && tmr_before(a[l].deadline, a[m].deadline)) m = l;
        if (r < n && tmr_before(a[r].deadline, a[m].deadline)) m = r;
        if (m == i) return;
        tmr_t t = a[i]; a[i] = a[m]; a[m] = t;
        i = m;
    }
}

bool heap_push(theap_t *h, tmr_t t)
{
    if (h->n == HEAP_CAP) return false;
    h->a[h->n] = t;
    sift_up(h->a, h->n);
    h->n++;
    return true;
}

bool heap_pop(theap_t *h, tmr_t *out)
{
    if (h->n == 0u) return false;
    *out = h->a[0];
    h->n--;
    h->a[0] = h->a[h->n];                              /* the last leaf fills the hole */
    sift_down(h->a, h->n, 0u);
    return true;
}

void heapify(theap_t *h)
{
    for (int i = (int)h->n / 2 - 1; i >= 0; i--) sift_down(h->a, h->n, (uint8_t)i);   /* O(n) */
}

void topk_add(topk_t *t, uint16_t v)
{
    if (t->n < t->k) {                                 /* not full: insert with sift-up */
        uint8_t i = t->n++;
        t->a[i] = v;
        while (i > 0u) { uint8_t p = (uint8_t)((i - 1u) / 2u); if (t->a[p] <= t->a[i]) break;
                         uint16_t x = t->a[p]; t->a[p] = t->a[i]; t->a[i] = x; i = p; }
    } else if (v > t->a[0]) {                          /* larger than the smallest kept: replace the root */
        t->a[0] = v;
        uint8_t i = 0;
        for (;;) {
            uint8_t l = (uint8_t)(2u * i + 1u), r = (uint8_t)(l + 1u), m = i;
            if (l < t->n && t->a[l] < t->a[m]) m = l;
            if (r < t->n && t->a[r] < t->a[m]) m = r;
            if (m == i) break;
            uint16_t x = t->a[i]; t->a[i] = t->a[m]; t->a[m] = x; i = m;
        }
    }
}

/* ---------------------------------------------------------------- 9.3 a heap with a position table */
static void swap_pos(iheap_t *q, uint8_t a, uint8_t b)
{
    tmr_t x = q->h.a[a]; q->h.a[a] = q->h.a[b]; q->h.a[b] = x;
    q->pos[q->h.a[a].id] = a; q->pos[q->h.a[b].id] = b;   /* the two timers moved: so do their entries */
}

static void up_pos(iheap_t *q, uint8_t i)
{
    while (i > 0u) {
        uint8_t p = (uint8_t)((i - 1u) / 2u);
        if (!tmr_before(q->h.a[i].deadline, q->h.a[p].deadline)) return;
        swap_pos(q, i, p); i = p;
    }
}

static void down_pos(iheap_t *q, uint8_t i)
{
    for (;;) {
        uint8_t l = (uint8_t)(2u * i + 1u), r = (uint8_t)(l + 1u), m = i;
        if (l < q->h.n && tmr_before(q->h.a[l].deadline, q->h.a[m].deadline)) m = l;
        if (r < q->h.n && tmr_before(q->h.a[r].deadline, q->h.a[m].deadline)) m = r;
        if (m == i) return;
        swap_pos(q, i, m); i = m;
    }
}

void iheap_init(iheap_t *q)
{
    q->h.n = 0u;
    for (uint8_t i = 0; i < IHEAP_IDS; i++) q->pos[i] = NIL8;
}

static void remove_at(iheap_t *q, uint8_t i)                 /* the last item fills the hole, then climbs or sinks */
{
    q->pos[q->h.a[i].id] = NIL8;
    q->h.n--;
    if (i == q->h.n) return;                                   /* it was the last item */
    uint8_t moved = q->h.a[q->h.n].id;
    q->h.a[i] = q->h.a[q->h.n]; q->pos[moved] = i;
    up_pos(q, i);                                              /* it climbs, or ... */
    down_pos(q, q->pos[moved]);                                /* ... it sinks: only one of the two moves it */
}

bool iheap_start(iheap_t *q, uint8_t id, uint32_t deadline)
{
    if (id >= IHEAP_IDS) return false;
    if (q->pos[id] != NIL8) remove_at(q, q->pos[id]);          /* running: restart it with the new deadline */
    if (q->h.n == HEAP_CAP) return false;
    uint8_t i = q->h.n++;
    q->h.a[i] = (tmr_t){ deadline, id }; q->pos[id] = i;
    up_pos(q, i);
    return true;
}

bool iheap_pop(iheap_t *q, tmr_t *out)
{
    if (q->h.n == 0u) return false;
    *out = q->h.a[0];
    remove_at(q, 0u);
    return true;
}

bool iheap_cancel(iheap_t *q, uint8_t id)
{
    if (id >= IHEAP_IDS || q->pos[id] == NIL8) return false;   /* not running: already fired, or never started */
    remove_at(q, q->pos[id]);
    return true;
}

/* ---------------------------------------------------------------- 9.4 timer wheel */
void wheel_init(wheel_t *w)
{
    for (uint8_t s = 0; s < WHEEL_SLOTS; s++) w->slot[s] = NIL8;
    for (uint8_t i = 0; i < WHEEL_POOL; i++) w->e[i].next = (uint8_t)(i + 1u < WHEEL_POOL ? i + 1u : NIL8);
    w->free_head = 0u; w->now = 0u;
}

bool wheel_add(wheel_t *w, uint32_t delay, uint8_t id)
{
    if (delay == 0u || w->free_head == NIL8) return false;
    uint8_t k = w->free_head; w->free_head = w->e[k].next;
    uint32_t at = w->now + delay;                      /* the tick at which it expires */
    uint8_t s = (uint8_t)(at & (WHEEL_SLOTS - 1u));
    w->e[k].rounds = (uint16_t)((delay - 1u) / WHEEL_SLOTS);   /* full turns to wait */
    w->e[k].id = id;
    w->e[k].next = w->slot[s]; w->slot[s] = k;         /* O(1): push on the slot's list */
    return true;
}

size_t wheel_tick(wheel_t *w, uint8_t *fired, size_t cap)
{
    w->now++;
    uint8_t s = (uint8_t)(w->now & (WHEEL_SLOTS - 1u)), *link = &w->slot[s];
    size_t n = 0;
    while (*link != NIL8) {                            /* visit only this slot's list */
        uint8_t k = *link;
        if (w->e[k].rounds == 0u) {
            if (n < cap) fired[n] = w->e[k].id;
            n++;
            *link = w->e[k].next;                      /* unlink, return to the free list */
            w->e[k].next = w->free_head; w->free_head = k;
        } else {
            w->e[k].rounds--;
            link = &w->e[k].next;
        }
    }
    return n;
}

