/* Chapter 9 labs — check your "Your turn" functions on the PC (no board needed).
 *   cd examples/ch09_heaps/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/heap.c -o check && ./check
 * Each task prints "correct" or "WRONG" with a hint. Speed is measured on the board, not here.
 */
#include <stdio.h>
#include <string.h>
#include "your_turn.h"

static void report(const char *lab, int ok, const char *hint)
{
    printf("%s: %s", lab, ok ? "correct\n" : "WRONG");
    if (!ok) printf("  (%s)\n", hint);
}

static uint32_t rs = 9u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

static int valid(const iheap_t *q)
{
    for (uint8_t i = 1; i < q->h.n; i++) if (tmr_before(q->h.a[i].deadline, q->h.a[(i - 1u) / 2u].deadline)) return 0;
    for (uint8_t i = 0; i < q->h.n; i++) if (q->pos[q->h.a[i].id] != i) return 0;
    return 1;
}

int main(void)
{
    /* Lab 9.1 */
    int ok = 1;
    for (int r = 0; r < 2000 && ok; r++) {
        theap_t h; h.n = (uint8_t)(rnd() % 33u); uint32_t base = rnd();
        uint32_t sum = 0;
        for (uint8_t i = 0; i < h.n; i++) { h.a[i].deadline = base + rnd() % 50000u; h.a[i].id = i; sum += h.a[i].id + h.a[i].deadline; }
        yt_heapify(&h);
        uint32_t sum2 = 0;
        for (uint8_t i = 0; i < h.n; i++) { sum2 += h.a[i].id + h.a[i].deadline;
            if (i && tmr_before(h.a[i].deadline, h.a[(i - 1u) / 2u].deadline)) ok = 0; }
        if (sum2 != sum) ok = 0;
    }
    report("Lab 9.1 yt_heapify", ok, "for i from n/2 - 1 down to 0: let a[i] sink (swap with its earlier child while that child is earlier); compare with tmr_before");

    /* Lab 9.2 */
    ok = 1;
    for (int r = 0; r < 3000 && ok; r++) {
        iheap_t q; iheap_init(&q); uint32_t base = rnd(); uint8_t n = (uint8_t)(1u + rnd() % 32u);
        for (uint8_t i = 0; i < n; i++) (void)iheap_start(&q, i, base + rnd() % 50000u);
        uint8_t id = (uint8_t)(rnd() % 32u); uint32_t d = base + rnd() % 60000u;
        int running = q.pos[id] != NIL8;
        if (yt_change(&q, id, d) != running) ok = 0;
        if (!valid(&q) || q.h.n != n) ok = 0;
        if (running && q.h.a[q.pos[id]].deadline != d) ok = 0;
    }
    report("Lab 9.2 yt_change", ok, "write the deadline into a[pos[id]], then climb while earlier than the parent, else sink while a child is earlier; every swap also writes pos[] of both timers");

    /* Lab 9.3 */
    ok = 1;
    for (int r = 0; r < 2000 && ok; r++) {
        wheel_t w; wheel_init(&w); for (uint32_t t = rnd() % 20u; t > 0u; t--) { uint8_t f[32]; (void)wheel_tick(&w, f, 32); }
        uint32_t best = 0xFFFFFFFFu; uint8_t n = (uint8_t)(rnd() % 10u);
        for (uint8_t i = 0; i < n; i++) { uint32_t d = 1u + rnd() % 100u; (void)wheel_add(&w, d, i); if (d < best) best = d; }
        if (yt_wheel_next(&w) != best) ok = 0;
    }
    report("Lab 9.3 yt_wheel_next", ok, "slot s is next visited after ((s - now - 1) & 7) + 1 ticks; an entry with r rounds left fires 8 r ticks after that; take the smallest over all entries of all slots");
    return 0;
}
