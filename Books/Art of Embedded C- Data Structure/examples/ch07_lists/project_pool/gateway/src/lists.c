/* Chapter 7 — Linked Lists and Memory Pools: implementations (see lists.h). */
#include <string.h>
#include "lists.h"

/* ---------------------------------------------------------------- §7.2 lists */
node_t *list_reverse(node_t *head)
{
    node_t *prev = NULL, *cur = head;
    while (cur != NULL) {
        node_t *nxt = cur->next;             /* save    */
        cur->next = prev;                    /* rewire  */
        prev = cur; cur = nxt;               /* advance */
    }
    return prev;
}

node_t *list_merge(node_t *a, node_t *b)
{
    node_t dummy = { 0, NULL }, *tail = &dummy;
    while (a != NULL && b != NULL) {
        if (a->key <= b->key) { tail->next = a; a = a->next; }   /* <= keeps equal keys in order */
        else                  { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = (a != NULL) ? a : b;
    return dummy.next;
}

node_t *list_middle(node_t *head)
{
    node_t *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) { slow = slow->next; fast = fast->next->next; }
    return slow;
}

bool list_has_cycle(const node_t *head)
{
    const node_t *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next; fast = fast->next->next;
        if (slow == fast) return true;       /* same node, not same value */
    }
    return false;
}

/* ---------------------------------------------------------------- §7.3 intrusive lists */
void timer_insert(link_t *head, soft_timer_t *t)
{
    link_t *p = head;                        /* head is a dummy link */
    while (p->next != NULL) {
        soft_timer_t *q = CONTAINER_OF(p->next, soft_timer_t, link);
        if ((int32_t)(t->deadline - q->deadline) < 0) break;     /* t is earlier (wrap-safe, Chapter 5) */
        p = p->next;
    }
    t->link.next = p->next;
    p->next = &t->link;
}

bool timer_cancel(link_t *head, soft_timer_t *t)
{
    for (link_t *p = head; p->next != NULL; p = p->next) {   /* find the link BEFORE t: O(n) */
        if (p->next == &t->link) {
            p->next = t->link.next;                          /* unlink: one pointer changes */
            t->link.next = NULL;
            return true;
        }
    }
    return false;                                            /* not in the list */
}

soft_timer_t *timer_pop_due(link_t *head, uint32_t now)
{
    link_t *first = head->next;
    if (first == NULL) return NULL;
    soft_timer_t *t = CONTAINER_OF(first, soft_timer_t, link);
    if ((int32_t)(now - t->deadline) < 0) return NULL;          /* the first is not due: none is */
    head->next = first->next;  first->next = NULL;
    return t;
}

void fifo_init(fifo_t *q) { q->head.next = NULL; q->tail = &q->head; q->n = 0u; q->max = 0u; }

void fifo_push(fifo_t *q, link_t *l)
{
    l->next = NULL;
    q->tail->next = l;                                         /* behind the last one */
    q->tail = l;
    if (++q->n > q->max) q->max = q->n;
}

link_t *fifo_pop(fifo_t *q)
{
    link_t *l = q->head.next;
    if (l == NULL) return NULL;
    q->head.next = l->next;
    if (q->head.next == NULL) q->tail = &q->head;              /* the queue is empty again */
    l->next = NULL;
    q->n--;
    return l;
}

/* ---------------------------------------------------------------- §7.4 pool */
void pool_init(pool_t *p)
{
    p->free_list = NULL;
    for (uint32_t i = POOL_BLOCKS; i-- > 0u; ) {      /* thread every block onto the free list */
        p->mem[i].next = p->free_list;                /* a free block stores the next free block */
        p->free_list = &p->mem[i];
        p->in_use[i] = 0u;
    }
    p->free_now = p->free_min = (uint16_t)POOL_BLOCKS;
}

void *pool_alloc(pool_t *p)
{
    pool_block_t *blk = p->free_list;
    if (blk == NULL) return NULL;                     /* empty: the caller must handle it */
    p->free_list = blk->next;
    p->in_use[blk - p->mem] = 1u;
    p->free_now--;
    if (p->free_now < p->free_min) p->free_min = p->free_now;
    return blk;
}

bool pool_free(pool_t *p, void *ptr)
{
    uintptr_t a = (uintptr_t)ptr, base = (uintptr_t)p->mem;
    if (a < base || a >= base + sizeof p->mem || (a - base) % sizeof(pool_block_t) != 0u) return false;  /* not a block */
    size_t idx = (a - base) / sizeof(pool_block_t);
    if (!p->in_use[idx]) return false;                /* double free */
    p->in_use[idx] = 0u;
    p->mem[idx].next = p->free_list;
    p->free_list = &p->mem[idx];
    p->free_now++;
    return true;
}

/* ---------------------------------------------------------------- §7.4.1 a chain of pool blocks */
chunk_t *chain_alloc(pool_t *p, const uint8_t *src, size_t len)
{
    size_t need = 1u;
    for (size_t room = CHUNK_DATA; room < len; room += CHUNK_DATA) need++;   /* blocks for len bytes */
    if (need > p->free_now) return NULL;            /* all or none: check before taking any */
    chunk_t *head = NULL, **tail = &head;
    while (need-- > 0u) {
        chunk_t *c = (chunk_t *)pool_alloc(p);       /* cannot fail: checked above */
        size_t n = (len > CHUNK_DATA) ? CHUNK_DATA : len;
        memcpy(c->data, src, n);
        src += n;  len -= n;
        c->next = NULL;
        *tail = c;  tail = &c->next;                 /* append at the end of the chain */
    }
    return head;
}

void chain_read(const chunk_t *c, uint8_t *dst, size_t len)
{
    while (c != NULL && len > 0u) {
        size_t n = (len > CHUNK_DATA) ? CHUNK_DATA : len;
        memcpy(dst, c->data, n);
        dst += n;  len -= n;
        c = c->next;                                 /* follow the link to the next part */
    }
}

void chain_free(pool_t *p, chunk_t *c)
{
    while (c != NULL) {
        chunk_t *nxt = c->next;                      /* save: pool_free overwrites the link */
        (void)pool_free(p, c);
        c = nxt;                                     /* advance */
    }
}
