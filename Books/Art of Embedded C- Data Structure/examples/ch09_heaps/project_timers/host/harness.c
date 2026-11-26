/* Chapter 9 project — the host harness of the gateway's timer service.
 * One test per item of "What can go wrong" (§9.6). Bench time: one minute = 1 000 ms.
 *   cd examples/ch09_heaps/project_timers/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
 *       ../gateway/src/gw.c ../gateway/src/heap.c ../gateway/src/frontend.c ../gateway/src/hashcrc.c \
 *       ../gateway/src/crc16_table.c -o h && ./h
 */
#include <stdio.h>
#include <string.h>
#include "io_fake.h"

static int pass, fail;
#define CHECK(c) do { if (c) pass++; else { fail++; if (fail <= 10) printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)
#define MIN 1000u                                  /* one minute on the bench */
#define BATCH 0x2F31A000u

static gw_t g;
static uint16_t seq[16];

static void run(uint32_t ms) { for (uint32_t t = 0; t < ms; t++) { fake_ms++; gw_poll(&g); } }   /* one pass per ms */
static void send(uint8_t type, uint32_t id, uint16_t s, uint16_t mean)   /* one packet, byte by byte, as from Serial1 */
{
    uint8_t p[PKT_MAX];
    p[0] = type; p[1] = (uint8_t)id; p[2] = (uint8_t)(id >> 8); p[3] = (uint8_t)(id >> 16); p[4] = (uint8_t)(id >> 24);
    p[5] = (uint8_t)s; p[6] = (uint8_t)(s >> 8);
    uint8_t len = 0;
    if (type == PKT_DATA) { len = 7; uint16_t v[3] = { mean, (uint16_t)(mean - 3u), (uint16_t)(mean + 4u) };
        for (int i = 0; i < 3; i++) { p[8 + 2 * i] = (uint8_t)v[i]; p[9 + 2 * i] = (uint8_t)(v[i] >> 8); } p[14] = 1; }
    p[7] = len;
    pkt_put_crc(p, (uint8_t)(PKT_HDR + len));
    for (uint8_t i = 0; i < PKT_HDR + len + 2u; i++) gw_radio_byte(&g, p[i]);
    run(5u);                                       /* a pause of 5 ms: the next packet starts clean */
}
static void data(int i, uint16_t mean) { send(PKT_DATA, BATCH + 16u * (uint32_t)i, ++seq[i], mean); }
static int count(const char *s) { int n = 0; for (const char *p = fake_out; (p = strstr(p, s)) != NULL; p++) n++; return n; }
static uint8_t used(void) { uint8_t n = 0; for (int k = 0; k < 16; k++) n = (uint8_t)(n + g.fe.node[k].used); return n; }
static bool heap_ok(void)
{
    for (uint8_t i = 1; i < g.timers.h.n; i++) if (tmr_before(g.timers.h.a[i].deadline, g.timers.h.a[(i - 1u) / 2u].deadline)) return false;
    for (uint8_t i = 0; i < g.timers.h.n; i++) if (g.timers.pos[g.timers.h.a[i].id] != i) return false;
    return true;
}

static void start(uint32_t t0)
{
    fake_reset(t0); memset(seq, 0, sizeof seq);
    CHECK(gw_init(&g, &io_fake, fake_led, MIN) == -1);
    for (int i = 0; i < 16; i++) send(PKT_JOIN, BATCH + 16u * (uint32_t)((i * 7) % 16), 0, 0);
    for (int i = 0; i < 16; i++) data(i, (uint16_t)(1600 + 40 * i));
}

int main(void)
{
    /* 1. A node goes silent: forgotten after one hour, exactly once; the others stay; 19 timers, then 18 */
    start(1000u);
    CHECK(used() == 16 && g.timers.h.n == 19 && heap_ok());
    for (int m = 0; m < 75; m++) {                 /* 75 minutes: every node but node 3 sends every 5 minutes */
        if (m % 5 == 0) for (int i = 0; i < 16; i++) if (i != 3) data(i, (uint16_t)(1600 + 40 * i));
        run(MIN);
        if (m == 58) CHECK(count("FORGET 2F31A030") == 0);
    }
    CHECK(count("FORGET 2F31A030") == 1 && count("FORGET") == 1);
    CHECK(used() == 15 && g.timers.h.n == 18 && heap_ok());
    { uint16_t num; CHECK(!ht_find(&g.fe.ht, BATCH + 48u, &num, NULL)); }
    CHECK(count("REPORT") == 7);                    /* every 10 minutes */
    CHECK(fake_led_toggles >= 2u * 75u - 4u);       /* the heartbeat: one toggle every 500 ms */
    CHECK(g.late_max <= 1u);

    /* 2. The counter wraps: start just before 2^32; the timers fire in order, once, across the wrap */
    start(0xFFFFF000u);
    for (int m = 0; m < 70; m++) { if (m % 5 == 0) for (int i = 0; i < 16; i++) if (i != 5) data(i, 1700); run(MIN); }
    CHECK(count("FORGET 2F31A050") == 1 && count("FORGET") == 1 && used() == 15);
    CHECK(count("REPORT") == 7 && g.late_max <= 1u && heap_ok());

    /* 3. A node removed on purpose: its timer is cancelled at once, and no FORGET comes later */
    start(1000u);
    { uint16_t num; CHECK(ht_find(&g.fe.ht, BATCH + 16u * 9u, &num, NULL));
      CHECK(g.timers.pos[num] != NIL8);
      CHECK(gw_remove(&g, BATCH + 16u * 9u));
      CHECK(g.timers.pos[num] == NIL8 && g.timers.h.n == 18 && heap_ok() && used() == 15);
      CHECK(!gw_remove(&g, BATCH + 16u * 9u)); }  /* not there any more */
    for (int m = 0; m < 70; m++) { if (m % 5 == 0) for (int i = 0; i < 16; i++) if (i != 9) data(i, 1700); run(MIN); }
    CHECK(count("REMOVED 2F31A090") == 1 && count("FORGET") == 0 && g.timers.h.n == 18);

    /* 4. A forgotten node joins again: it gets a new check, and is forgotten again after another silent hour */
    start(1000u);
    for (int m = 0; m < 65; m++) { if (m % 5 == 0) for (int i = 1; i < 16; i++) data(i, 1700); run(MIN); }
    CHECK(count("FORGET 2F31A000") == 1 && g.timers.h.n == 18);
    send(PKT_JOIN, BATCH, 0, 0);
    CHECK(used() == 16 && g.timers.h.n == 19 && heap_ok());
    for (int m = 0; m < 65; m++) { if (m % 5 == 0) for (int i = 1; i < 16; i++) data(i, 1700); run(MIN); }
    CHECK(count("FORGET 2F31A000") == 2);

    /* 5. A burst of 16 packets in one millisecond: the timers stay on time */
    start(5000u); uint32_t ok0 = g.fe.st.ok;
    for (int i = 0; i < 16; i++) data(i, 1800);
    run(3u * MIN);
    CHECK(g.fe.st.ok - ok0 == 16 && g.late_max <= 1u);

    printf("timer service harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(gw_t) = %zu bytes: front end %zu, timers %zu (heap %zu, positions %zu)\n", sizeof g, sizeof g.fe,
           sizeof g.timers, sizeof g.timers.h, sizeof g.timers.pos);
    return fail ? 1 : 0;
}
