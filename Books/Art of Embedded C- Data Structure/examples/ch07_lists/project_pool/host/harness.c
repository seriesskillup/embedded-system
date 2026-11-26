/* Chapter 7 project — the host harness of the packet pool, the receive queue and the timer list.
 * One test per item of "What can go wrong" (§7.6). Bench time: one minute = 1 000 ms.
 *   cd examples/ch07_lists/project_pool/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
 *       ../gateway/src/rxq.c ../gateway/src/lists.c -o h && ./h
 */
#include <stdio.h>
#include <string.h>
#include "io_fake.h"

static int pass, fail;
#define CHECK(c) do { if (c) pass++; else { fail++; if (fail <= 10) printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)
#define MIN 1000u

static rxq_t g;
static void run(uint32_t ms) { for (uint32_t t = 0; t < ms; t++) { fake_ms++; rxq_poll(&g); } }
static int count(const char *s) { int n = 0; for (const char *p = fake_out; (p = strstr(p, s)) != NULL; p++) n++; return n; }
static size_t make(uint8_t *p, uint8_t type, uint32_t id, uint16_t seq, uint8_t len)   /* a packet of Chapter 8's layout */
{
    p[0] = type; p[1] = (uint8_t)id; p[2] = (uint8_t)(id >> 8); p[3] = (uint8_t)(id >> 16); p[4] = (uint8_t)(id >> 24);
    p[5] = (uint8_t)seq; p[6] = (uint8_t)(seq >> 8); p[7] = len;
    for (uint8_t i = 0; i < len + 2u; i++) p[8 + i] = (uint8_t)(i * 37u + seq);
    return 8u + len + 2u;
}
static void send(uint16_t seq) { uint8_t p[PKT_MAX]; size_t n = make(p, 'D', 0x2F31A040u, seq, 7); fake_radio(p, n); run(5); }
static bool pool_whole(void)
{
    if (g.pool.free_now + g.rxq.n != POOL_BLOCKS) return false;     /* every block: free or queued */
    uint32_t n = 0; for (pool_block_t *b = g.pool.free_list; b != NULL && n <= POOL_BLOCKS; b = b->next) n++;
    return n == g.pool.free_now;
}

int main(void)
{
    /* 1. One packet: in, out as a PKT line, its block back in the pool */
    fake_reset(1000u); rxq_init(&g, &io_fake, MIN);
    send(17);
    CHECK(count("PKT 17 44 40A0312F 1100 07") == 0);                 /* the hex is one word */
    CHECK(count("PKT 17 4440A0312F110007") == 1 && g.forwarded == 1 && g.pool.free_now == POOL_BLOCKS && pool_whole());

    /* 2. A burst while the consumer is held: 8 packets queued, 4 dropped and counted; then out in order */
    fake_out_clear();
    fake_type("hold 2000"); run(1);
    CHECK(count("HOLD 2000 ms") == 1 && g.held);
    for (uint16_t s = 100; s < 112; s++) send(s);                    /* 12 packets */
    CHECK(g.rxq.n == 8 && g.dropped_full == 4 && g.pool.free_min == 0 && g.forwarded == 1 && pool_whole());
    run(2000);                                                        /* the hold ends: one packet per pass */
    CHECK(!g.held && g.forwarded == 9 && g.rxq.n == 0 && g.pool.free_now == POOL_BLOCKS && pool_whole());
    { const char *a = strstr(fake_out, "PKT 17 4440A0312F6400"), *b = strstr(fake_out, "PKT 17 4440A0312F6B00"); CHECK(a && b && a < b); }   /* seq 100 before 107 */
    CHECK(count("PKT 17 4440A0312F6C00") == 0);                               /* seq 108 was dropped */

    /* 3. A hold cancelled from the middle of the timer list; a restart replaces the old deadline */
    fake_type("hold 5000"); run(1);
    soft_timer_t *first = CONTAINER_OF(g.timers.next, soft_timer_t, link);
    CHECK(g.held && first->id == T_BEAT);                             /* the hold is behind the heartbeat */
    fake_type("hold 0"); run(1);
    CHECK(!g.held);
    { int n = 0; for (link_t *l = g.timers.next; l; l = l->next) n++; CHECK(n == 2); }      /* beat and report */
    fake_type("hold 300"); run(1); fake_type("hold 900"); run(1);
    { int n = 0; for (link_t *l = g.timers.next; l; l = l->next) n++; CHECK(n == 3); }      /* one hold entry */
    run(400); CHECK(g.held); run(600); CHECK(!g.held);

    /* 4. A lost byte: the pause starts a new packet; a length byte above 16 is refused */
    uint32_t len0 = g.dropped_len, fw0 = g.forwarded;
    { uint8_t p[PKT_MAX]; size_t n = make(p, 'D', 0x2F31A050u, 7, 7); fake_radio(p, n - 1); run(10); }   /* one byte missing */
    send(8);
    CHECK(g.dropped_len == len0 + 1 && g.forwarded == fw0 + 1 && count("PKT 17 4440A0312F0800") == 1);
    { uint8_t bad[8] = { 'D', 1, 2, 3, 4, 5, 6, 40 }; fake_radio(bad, 8); run(10); }
    CHECK(g.dropped_len == len0 + 2 && pool_whole());

    /* 5. The timers: the heartbeat every 500 ms, the report every 10 minutes, across the wrap of the clock */
    fake_reset(0xFFFFF000u); rxq_init(&g, &io_fake, MIN);
    run(30u * MIN);
    CHECK(fake_led_toggles >= 59u && fake_led_toggles <= 60u);
    CHECK(count("REPORT") == 3 && g.late_max <= 1u);
    { uint32_t prev = 0; bool sorted = true; int k = 0;
      for (link_t *l = g.timers.next; l; l = l->next, k++) { uint32_t d = CONTAINER_OF(l, soft_timer_t, link)->deadline;
          if (k && (int32_t)(d - prev) < 0) { sorted = false; } prev = d; }
      CHECK(sorted && k == 2); }

    /* 6. 20 000 packets of random sizes, with random holds: no block is ever lost, the order is kept */
    fake_reset(5000u); rxq_init(&g, &io_fake, MIN);
    uint32_t q = 7u, sent = 0;
    for (int i = 0; i < 20000; i++) {
        q = q * 1664525u + 1013904223u;
        if ((q >> 24) < 4u) { char cmd[24]; snprintf(cmd, sizeof cmd, "hold %u", (unsigned)((q >> 8) % 60u)); fake_type(cmd); }
        uint8_t p[PKT_MAX]; size_t n = make(p, 'D', 0x2F31A000u + (q >> 28), (uint16_t)i, (uint8_t)((q >> 12) % 17u));
        fake_radio(p, n); sent++;
        run(4u);
        if (!pool_whole()) { CHECK(pool_whole()); break; }
    }
    run(3000);
    CHECK(g.received == sent && g.forwarded + g.dropped_full == sent && g.rxq.n == 0 && g.pool.free_now == POOL_BLOCKS);
    CHECK(g.dropped_full > 0u && g.pool.free_min == 0u && g.rxq.max == POOL_BLOCKS);
    printf("20 000 packets: %u forwarded, %u dropped with the pool empty, queue max %u\n", g.forwarded, g.dropped_full, g.rxq.max);

    /* 7. The double free and the foreign pointer are refused (the pool of §7.4) */
    { void *b = pool_alloc(&g.pool); CHECK(pool_free(&g.pool, b) && !pool_free(&g.pool, b)); int x; CHECK(!pool_free(&g.pool, &x)); }

    printf("packet pool and receive queue harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(rxq_t) = %zu bytes: pool %zu, timers %zu, the rest %zu; one block %zu\n", sizeof g, sizeof g.pool,
           sizeof g.t, sizeof g - sizeof g.pool - sizeof g.t, sizeof(pool_block_t));
    return fail ? 1 : 0;
}
