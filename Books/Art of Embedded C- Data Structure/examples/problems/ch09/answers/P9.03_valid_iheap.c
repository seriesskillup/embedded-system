/* P9.03 — sample answer. Try the problem first! */
#include "../P9.03_valid_iheap/problem.h"

bool iheap_valid(const iheap_t *q)
{
    for (uint8_t i = 1; i < q->n; i++)                               /* 1. the heap rule, wrap-safe */
        if ((int32_t)(q->a[i].deadline - q->a[(i - 1u) / 2u].deadline) < 0) return false;
    for (uint8_t i = 0; i < q->n; i++)                               /* 2. every item finds itself */
        if (q->a[i].id >= IDS || q->pos[q->a[i].id] != i) return false;
    for (uint8_t id = 0; id < IDS; id++) {                           /* 3. no ghosts: a position is 0xFF or ... */
        uint8_t p = q->pos[id];
        if (p != NIL8 && (p >= q->n || q->a[p].id != id)) return false;   /* ... an item with this id */
    }
    return true;                                                     /* 2 and 3 together: no id twice */
}
