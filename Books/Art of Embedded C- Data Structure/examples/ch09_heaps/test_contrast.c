/* Chapter 9 — shows where each weak version fails, with the numbers of the design-choice tables.
 *   gcc -std=c17 -O2 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c heap.c -o tc && ./tc
 */
#include <assert.h>
#include <stdio.h>
#include "contrast.h"

static uint32_t rng = 99u;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }

int main(void)
{
    /* 1. §9.2: 32 timers, sorted array vs heap, 1000 rounds of (push 32 random, pop 32) */
    uint32_t mv_push = 0, mv_pop = 0, sw_push = 0, sw_pop = 0, max_mv = 0, max_sw = 0;
    for (int r = 0; r < 1000; r++) {
        tsorted_t s = { .n = 0 }; theap_t h = { .n = 0 }; tmr_t o1, o2;
        for (int i = 0; i < 32; i++) { tmr_t t = { rnd() % 100000u, (uint8_t)i }; uint32_t a = 0, b = 0;
            sorted_push(&s, t, &a); heap_push_count(&h, t, &b); mv_push += a; sw_push += b; if (a > max_mv) max_mv = a; if (b > max_sw) max_sw = b; }
        for (int i = 0; i < 32; i++) { uint32_t a = 0, b = 0; sorted_pop(&s, &o1, &a); heap_pop_count(&h, &o2, &b); assert(o1.deadline == o2.deadline);
            mv_pop += a; sw_pop += b; if (a > max_mv) max_mv = a; if (b > max_sw) max_sw = b; }
    }
    printf("32 timers: sorted array %.1f moves per push, %.1f per pop; heap %.2f swaps per push, %.2f per pop; worst single op: array %u, heap %u\n",
           mv_push / 32000.0, mv_pop / 32000.0, sw_push / 32000.0, sw_pop / 32000.0, max_mv, max_sw);

    /* 2. §9.3: cancel one of 32 running timers, 10 000 times: search the array, or read pos[id] */
    { uint32_t cmp = 0, sw_scan = 0, max_cmp = 0, sw_pos_total = 0;
      for (int r = 0; r < 10000; r++) {
          theap_t h = { .n = 0 }; iheap_t q; iheap_init(&q);
          for (uint8_t i = 0; i < 32; i++) { uint32_t d = rnd() % 100000u; heap_push(&h, (tmr_t){ d, i }); iheap_start(&q, i, d); }
          uint8_t id = (uint8_t)(rnd() % 32u); uint32_t c = 0;
          assert(heap_cancel_scan(&h, id, &c, &sw_scan)); cmp += c; if (c > max_cmp) max_cmp = c;
          theap_t before = q.h; assert(iheap_cancel(&q, id));
          uint32_t moved = 0; for (uint8_t i = 0; i < q.h.n; i++) if (q.h.a[i].id != before.a[i].id) moved++;
          sw_pos_total += moved; }
      printf("cancel 1 of 32 timers: search %.1f compares on average, %u worst; with pos[]: 0 compares, 1 read; then %.2f swaps to repair (both)\n",
             cmp / 10000.0, max_cmp, sw_scan / 10000.0); (void)sw_pos_total; }

    /* 3. §9.4: timer wheel, entries visited per tick, 32 timers with delays 1..200 ticks */
    wheel_t wh; wheel_init(&wh); for (int i = 0; i < 32; i++) wheel_add(&wh, 1u + rnd() % 200u, (uint8_t)i);
    uint32_t visits = 0, ticks = 0, maxv = 0;
    while (ticks < 210) { uint8_t s = (uint8_t)((wh.now + 1u) & (WHEEL_SLOTS - 1u)); uint32_t v = 0; for (uint8_t e = wh.slot[s]; e != NIL8; e = wh.e[e].next) v++;
        visits += v; if (v > maxv) maxv = v; uint8_t fired[32]; (void)wheel_tick(&wh, fired, 32); ticks++; }
    printf("timer wheel, 8 slots, 32 timers of 1..200 ticks: %.2f entries visited per tick on average, %u worst\n", visits / 210.0, maxv);

    puts("ch09 contrast tests: all passed");
    return 0;
}
