/* Chapter 7 — host-test of the lists, the timer list, the FIFO queue and the pool.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_lists.c lists.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lists.h"

static void build(node_t *nodes, const int32_t *keys, int n) { for (int i = 0; i < n; i++) { nodes[i].key = keys[i]; nodes[i].next = (i + 1 < n) ? &nodes[i + 1] : NULL; } }

int main(void)
{
    int i;
    /* lists */
    node_t n1[5]; int32_t k1[] = {1, 2, 3, 4, 5}; build(n1, k1, 5);
    node_t *h = list_reverse(n1);
    for (int32_t k = 5; k >= 1; k--) { assert(h->key == k); h = h->next; }
    assert(h == NULL && list_reverse(NULL) == NULL);
    node_t a[3], b_nodes[4]; int32_t ka[] = {1, 4, 9}, kb[] = {2, 4, 5, 10}; build(a, ka, 3); build(b_nodes, kb, 4);
    int32_t merged[] = {1, 2, 4, 4, 5, 9, 10}; i = 0;
    for (node_t *m = list_merge(a, b_nodes); m != NULL; m = m->next) assert(m->key == merged[i++]);
    assert(i == 7 && list_merge(NULL, NULL) == NULL);
    build(n1, k1, 5); assert(list_middle(n1)->key == 3); build(n1, k1, 4); assert(list_middle(n1)->key == 3);
    assert(list_middle(NULL) == NULL);
    build(n1, k1, 5); assert(!list_has_cycle(n1)); n1[4].next = &n1[1]; assert(list_has_cycle(n1));
    /* intrusive timer list, sorted by deadline across the wrap */
    link_t head = { NULL };
    soft_timer_t t[4] = { {0xFFFFFFF0u, 1, {NULL}}, {5u, 2, {NULL}}, {0xFFFFFFF8u, 3, {NULL}}, {1u, 4, {NULL}} };
    for (int k = 0; k < 4; k++) timer_insert(&head, &t[k]);
    uint8_t order[] = {1, 3, 4, 2}; i = 0;
    for (link_t *l = head.next; l != NULL; l = l->next) assert(CONTAINER_OF(l, soft_timer_t, link)->id == order[i++]);
    assert(timer_cancel(&head, &t[2]) && !timer_cancel(&head, &t[2]));      /* cancel id 3, then again */
    uint8_t order2[] = {1, 4, 2}; i = 0;
    for (link_t *l = head.next; l != NULL; l = l->next) assert(CONTAINER_OF(l, soft_timer_t, link)->id == order2[i++]);
    assert(i == 3 && timer_cancel(&head, &t[0]) && timer_cancel(&head, &t[1]) && timer_cancel(&head, &t[3]) && head.next == NULL);
    /* timer_pop_due and the FIFO queue */
    { link_t hd = { NULL }; soft_timer_t u[3] = { {100u, 1, {NULL}}, {50u, 2, {NULL}}, {200u, 3, {NULL}} };
      for (int k = 0; k < 3; k++) timer_insert(&hd, &u[k]);
      assert(timer_pop_due(&hd, 49u) == NULL); assert(timer_pop_due(&hd, 50u)->id == 2); assert(timer_pop_due(&hd, 150u)->id == 1);
      assert(timer_pop_due(&hd, 150u) == NULL); assert(timer_pop_due(&hd, 0xFFFFFFFFu) == NULL);   /* 200 is after 0xFFFFFFFF: wrap-safe */
      assert(timer_pop_due(&hd, 200u)->id == 3 && hd.next == NULL); }
    { fifo_t q; fifo_init(&q); soft_timer_t u[4]; assert(fifo_pop(&q) == NULL);
      for (uint8_t k = 0; k < 4; k++) { u[k].id = k; fifo_push(&q, &u[k].link); }
      assert(q.n == 4 && q.max == 4);
      for (uint8_t k = 0; k < 2; k++) assert(CONTAINER_OF(fifo_pop(&q), soft_timer_t, link)->id == k);
      fifo_push(&q, &u[0].link); uint8_t want[3] = { 2, 3, 0 };
      for (int k = 0; k < 3; k++) assert(CONTAINER_OF(fifo_pop(&q), soft_timer_t, link)->id == want[k]);
      assert(fifo_pop(&q) == NULL && q.n == 0 && q.tail == &q.head && q.max == 4);
      fifo_push(&q, &u[1].link); assert(CONTAINER_OF(fifo_pop(&q), soft_timer_t, link)->id == 1); }
    /* pool: all blocks, empty, double free, foreign pointer, low-water mark */
    static pool_t p; pool_init(&p);
    void *blk[POOL_BLOCKS];
    for (uint32_t k = 0; k < POOL_BLOCKS; k++) { blk[k] = pool_alloc(&p); assert(blk[k] != NULL); }
    assert(pool_alloc(&p) == NULL && p.free_min == 0u);
    assert(pool_free(&p, blk[3]) && !pool_free(&p, blk[3]));          /* second free is refused */
    int local; assert(!pool_free(&p, &local));                          /* not from this pool     */
    assert(!pool_free(&p, (char *)blk[0] + 4));                         /* not a block start      */
    assert(pool_alloc(&p) == blk[3]);                                   /* the freed block returns */
    for (uint32_t k = 0; k < POOL_BLOCKS; k++) assert(pool_free(&p, blk[k]));
    assert(p.free_now == POOL_BLOCKS && p.free_min == 0u);
    /* §7.4.1 chains: 50 bytes take 2 blocks of 28 on the MCU (CHUNK_DATA + 22 on any machine); all or none */
    {
        uint8_t pkt[POOL_BLOCKS * CHUNK_DATA + 1], back[sizeof pkt];
        for (size_t k = 0; k < sizeof pkt; k++) pkt[k] = (uint8_t)(k * 7u + 1u);
        pool_init(&p);
        const size_t L1 = CHUNK_DATA + 22u;                 /* 50 bytes on a 32-bit MCU */
        chunk_t *s1 = chain_alloc(&p, pkt, L1);
        assert(s1 != NULL && s1->next != NULL && s1->next->next == NULL && p.free_now == POOL_BLOCKS - 2u);
        chain_read(s1, back, L1); assert(memcmp(pkt, back, L1) == 0);
        assert(chain_alloc(&p, pkt, (POOL_BLOCKS - 2u) * CHUNK_DATA + 1u) == NULL && p.free_now == POOL_BLOCKS - 2u);  /* too few: none taken */
        chunk_t *big = chain_alloc(&p, pkt, (POOL_BLOCKS - 2u) * CHUNK_DATA);
        assert(big != NULL && p.free_now == 0u);
        chain_read(big, back, (POOL_BLOCKS - 2u) * CHUNK_DATA); assert(memcmp(pkt, back, (POOL_BLOCKS - 2u) * CHUNK_DATA) == 0);
        chain_free(&p, s1); chain_free(&p, big);
        assert(p.free_now == POOL_BLOCKS);
        assert(chain_alloc(&p, pkt, sizeof pkt) == NULL && p.free_now == POOL_BLOCKS);   /* 225 bytes never fit 8 blocks */
        chunk_t *one = chain_alloc(&p, pkt, 1); assert(one != NULL && one->next == NULL); chain_free(&p, one);
        assert(p.free_now == POOL_BLOCKS);
    }
    puts("ch07 tests: all passed");
    return 0;
}
