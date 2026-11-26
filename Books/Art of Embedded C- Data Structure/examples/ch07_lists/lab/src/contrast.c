/* Chapter 7 — the weak versions from the design-choice boxes. For tests and labs only. */
#include "contrast.h"

/* WEAK: reverse without the save step: the rest of the list is lost */
node_t *list_reverse_nosave(node_t *head)
{
    node_t *prev = NULL, *cur = head;
    while (cur != NULL) {
        cur->next = prev;                             /* rewire first ...                     */
        prev = cur;
        cur = cur->next;                              /* ... so this reads prev: NULL, the end */
    }
    return prev;
}

void tarr_insert(tarr_t *t, uint32_t deadline, uint32_t *moves)
{
    uint16_t i = t->n;
    while (i > 0u && (int32_t)(t->d[i - 1u] - deadline) > 0) { t->d[i] = t->d[i - 1u]; i--; (*moves)++; }
    t->d[i] = deadline;
    t->n++;
}
bool tarr_cancel(tarr_t *t, uint32_t deadline, uint32_t *moves)
{
    for (uint16_t i = 0; i < t->n; i++)
        if (t->d[i] == deadline) {
            for (uint16_t j = i; j + 1u < t->n; j++) { t->d[j] = t->d[j + 1u]; (*moves)++; }
            t->n--;
            return true;
        }
    return false;
}

/* WEAK: free without checks: a double free puts the block on the free list twice */
void pool_free_nocheck(pool_t *p, void *ptr)
{
    pool_block_t *b = (pool_block_t *)ptr;
    b->next = p->free_list;
    p->free_list = b;
    p->free_now++;
}
