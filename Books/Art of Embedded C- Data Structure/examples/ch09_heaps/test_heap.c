/* Chapter 9 — host-test.
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_heap.c heap.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "heap.h"

static int cmp_u16d(const void *a, const void *b) { uint16_t x = *(const uint16_t *)a, y = *(const uint16_t *)b; return (x < y) - (x > y); }

static bool is_heap(const theap_t *h) { for (uint8_t i = 1; i < h->n; i++) if (tmr_before(h->a[i].deadline, h->a[(i - 1u) / 2u].deadline)) return false; return true; }

int main(void)
{
    srand(9);
    /* 9.2 heap: pops come out in deadline order, also across the 2^32 wrap */
    for (int trial = 0; trial < 2000; trial++) {
        theap_t h = { .n = 0 }; uint32_t base = (uint32_t)rand() * 7919u; int n = rand() % 33;
        for (int i = 0; i < n; i++) { tmr_t t = { base + (uint32_t)(rand() % 100000), (uint8_t)i }; assert(heap_push(&h, t) == (i < 32)); }
        tmr_t prev, cur; bool first = true;
        while (heap_pop(&h, &cur)) { if (!first) assert(!tmr_before(cur.deadline, prev.deadline)); prev = cur; first = false; }
    }
    /* the example of Figure 9.3 and Table 9.5: add 3, then remove the earliest */
    { theap_t h = { .n = 0 }; const uint32_t d[7] = { 5, 9, 12, 20, 15, 18, 30 };
      for (int i = 0; i < 7; i++) h.a[i] = (tmr_t){ d[i], (uint8_t)i };
      h.n = 7; assert(is_heap(&h));
      heap_push(&h, (tmr_t){ 3, 7 }); const uint32_t a1[8] = { 3, 5, 12, 9, 15, 18, 30, 20 };
      for (int i = 0; i < 8; i++) assert(h.a[i].deadline == a1[i]);
      tmr_t t; heap_pop(&h, &t); assert(t.deadline == 3); const uint32_t a2[7] = { 5, 9, 12, 20, 15, 18, 30 };
      for (int i = 0; i < 7; i++) assert(h.a[i].deadline == a2[i]); }
    { theap_t h; h.n = 20; for (int i = 0; i < 20; i++) { h.a[i].deadline = (uint32_t)(rand() % 1000); h.a[i].id = (uint8_t)i; }
      heapify(&h); assert(is_heap(&h)); }
    for (int trial = 0; trial < 500; trial++) {
        topk_t tk = { .n = 0, .k = 5 }; uint16_t all[300]; int n = 5 + rand() % 295;
        for (int i = 0; i < n; i++) { all[i] = (uint16_t)rand(); topk_add(&tk, all[i]); }
        qsort(all, (size_t)n, sizeof all[0], cmp_u16d);
        uint16_t kept[5]; memcpy(kept, tk.a, sizeof kept); qsort(kept, 5, sizeof kept[0], cmp_u16d);
        assert(memcmp(kept, all, sizeof kept) == 0);
    }
    /* 9.3 the heap with a position table, against a plain list: random start, restart, cancel and pop */
    for (int trial = 0; trial < 3000; trial++) {
        iheap_t q; iheap_init(&q); bool run[IHEAP_IDS] = { false }; uint32_t due[IHEAP_IDS] = { 0 }; uint32_t base = (uint32_t)rand() * 104729u;
        for (int op = 0; op < 200; op++) {
            uint8_t id = (uint8_t)((unsigned)rand() % IHEAP_IDS); int what = rand() % 4;
            if (what <= 1) { uint32_t dl = base + (uint32_t)(rand() % 50000); assert(iheap_start(&q, id, dl)); run[id] = true; due[id] = dl; }
            else if (what == 2) { assert(iheap_cancel(&q, id) == run[id]); run[id] = false; }
            else { tmr_t t; bool any = false; for (int k = 0; k < (int)IHEAP_IDS; k++) any |= run[k];
                   assert(iheap_pop(&q, &t) == any);
                   if (any) { assert(run[t.id] && due[t.id] == t.deadline);
                              for (int k = 0; k < (int)IHEAP_IDS; k++) if (run[k]) assert(!tmr_before(due[k], t.deadline));
                              run[t.id] = false; } }
            assert(is_heap(&q.h));
            for (uint8_t i = 0; i < q.h.n; i++) assert(q.pos[q.h.a[i].id] == i);
            uint8_t n = 0; for (int k = 0; k < (int)IHEAP_IDS; k++) { n = (uint8_t)(n + run[k]); if (!run[k]) assert(q.pos[k] == NIL8); }
            assert(n == q.h.n);
        }
    }
    /* 9.4 wheel: every timer fires exactly at its tick */
    for (int trial = 0; trial < 300; trial++) {
        wheel_t w; wheel_init(&w); uint32_t due[32]; int n = rand() % 32;
        for (int i = 0; i < n; i++) { uint32_t d = 1u + (uint32_t)(rand() % 50); due[i] = w.now + d; assert(wheel_add(&w, d, (uint8_t)i)); }
        int fired_count = 0;
        for (int t = 0; t < 60; t++) { uint8_t f[32]; size_t k = wheel_tick(&w, f, 32);
            for (size_t j = 0; j < k; j++) { assert(due[f[j]] == w.now); fired_count++; } }
        assert(fired_count == n);
    }
    puts("ch09 tests: all passed");
    return 0;
}
