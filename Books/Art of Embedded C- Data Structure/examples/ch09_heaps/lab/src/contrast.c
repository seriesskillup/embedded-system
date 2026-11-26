/* Chapter 9 — the weak versions from the design choices. For tests and labs only. */
#include "contrast.h"

bool sorted_push(tsorted_t *s, tmr_t t, uint32_t *moves)
{
    if (s->n == HEAP_CAP) return false;
    uint8_t i = s->n;
    while (i > 0u && tmr_before(t.deadline, s->a[i - 1u].deadline)) { s->a[i] = s->a[i - 1u]; i--; (*moves)++; }
    s->a[i] = t; s->n++;
    return true;
}

bool sorted_pop(tsorted_t *s, tmr_t *out, uint32_t *moves)
{
    if (s->n == 0u) return false;
    *out = s->a[0];
    for (uint8_t i = 1; i < s->n; i++) { s->a[i - 1u] = s->a[i]; (*moves)++; }   /* close the gap at the front */
    s->n--;
    return true;
}

bool heap_push_count(theap_t *h, tmr_t t, uint32_t *swaps)
{
    if (h->n == HEAP_CAP) return false;
    uint8_t i = h->n++;
    h->a[i] = t;
    while (i > 0u) { uint8_t p = (uint8_t)((i - 1u) / 2u); if (!tmr_before(h->a[i].deadline, h->a[p].deadline)) break;
                     tmr_t x = h->a[i]; h->a[i] = h->a[p]; h->a[p] = x; i = p; (*swaps)++; }
    return true;
}

bool heap_pop_count(theap_t *h, tmr_t *out, uint32_t *swaps)
{
    if (h->n == 0u) return false;
    *out = h->a[0]; h->n--; h->a[0] = h->a[h->n];
    uint8_t i = 0;
    for (;;) { uint8_t l = (uint8_t)(2u * i + 1u), r = (uint8_t)(l + 1u), m = i;
        if (l < h->n && tmr_before(h->a[l].deadline, h->a[m].deadline)) m = l;
        if (r < h->n && tmr_before(h->a[r].deadline, h->a[m].deadline)) m = r;
        if (m == i) break;
        tmr_t x = h->a[i]; h->a[i] = h->a[m]; h->a[m] = x; i = m; (*swaps)++; }
    return true;
}

/* Weak for a timer that is often cancelled: the heap does not know where timer id is, so it searches */
bool heap_cancel_scan(theap_t *h, uint8_t id, uint32_t *compares, uint32_t *swaps)
{
    uint8_t i = 0;
    while (i < h->n) { (*compares)++; if (h->a[i].id == id) break; i++; }
    if (i == h->n) return false;
    h->n--;
    if (i == h->n) return true;
    h->a[i] = h->a[h->n];
    for (;;) {                                                   /* climb ... */
        if (i == 0u) break;
        uint8_t p = (uint8_t)((i - 1u) / 2u);
        if (!tmr_before(h->a[i].deadline, h->a[p].deadline)) break;
        tmr_t x = h->a[i]; h->a[i] = h->a[p]; h->a[p] = x; i = p; (*swaps)++;
    }
    for (;;) {                                                   /* ... or sink */
        uint8_t l = (uint8_t)(2u * i + 1u), r = (uint8_t)(l + 1u), m = i;
        if (l < h->n && tmr_before(h->a[l].deadline, h->a[m].deadline)) m = l;
        if (r < h->n && tmr_before(h->a[r].deadline, h->a[m].deadline)) m = r;
        if (m == i) break;
        tmr_t x = h->a[i]; h->a[i] = h->a[m]; h->a[m] = x; i = m; (*swaps)++;
    }
    return true;
}
