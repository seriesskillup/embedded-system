/* P7.05 — sample answer. Try the problem first! */
#include "../P7.05_purge_node/problem.h"

size_t purge_node(fifo_t *q, uint32_t id, qpkt_t **freed, size_t cap)
{
    size_t k = 0;
    link_t *p = &q->head;                                    /* the link BEFORE the current packet */
    while (p->next != NULL) {
        qpkt_t *x = CONTAINER_OF(p->next, qpkt_t, link);
        if (x->node_id != id) { p = p->next; continue; }     /* keep it: advance */
        p->next = x->link.next;                              /* unlink: one pointer changes */
        if (q->tail == &x->link) q->tail = p;                /* it was the last: the tail moves back */
        x->link.next = NULL;
        q->n--;
        if (k < cap) freed[k] = x;
        k++;
    }
    return k;
}
