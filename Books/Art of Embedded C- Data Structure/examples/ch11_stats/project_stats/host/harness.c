/* Chapter 11 project — the host harness of the field statistics and the irrigation alarm (with the console of Chapter 10).
 * One test per item of "What can go wrong" (§11.5), the tests of Chapter 10, plus the commands. Bench time: one minute = 1 000 ms.
 *   cd examples/ch11_stats/project_stats/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
 *       ../gateway/src/gw.c ../gateway/src/cmd_trie.c ../gateway/src/bst.c ../gateway/src/heap.c \
 *       ../gateway/src/stats.c ../gateway/src/frontend.c ../gateway/src/hashcrc.c ../gateway/src/crc16_table.c -o h && ./h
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
    run(5u);                                       /* a pause of 5 ms (the main loop keeps running): the next packet starts clean */
}
static void data(int i, uint16_t mean) { send(PKT_DATA, BATCH + 16u * (uint32_t)i, ++seq[i], mean); }

static void type(const char *s) { while (*s) gw_console_char(&g, *s++); gw_console_char(&g, '\r'); run(50); }
static bool said(const char *s) { return strstr(fake_out, s) != NULL; }
static int count(const char *s) { int n = 0; for (const char *p = fake_out; (p = strstr(p, s)) != NULL; p++) n++; return n; }
static uint8_t used(void) { uint8_t n = 0; for (int k = 0; k < 16; k++) n = (uint8_t)(n + g.fe.node[k].used); return n; }
static size_t in_tree(void) { tkey_t k[TPOOL]; return tree_inorder(&g.tree, k, TPOOL); }

static void start(uint32_t t0, bool sorted_ids)
{
    fake_reset(t0); memset(seq, 0, sizeof seq);
    CHECK(gw_init(&g, &io_fake, &con_fake, MIN) == -1);
    for (int i = 0; i < 16; i++) { int k = sorted_ids ? i : (i * 7) % 16; send(PKT_JOIN, BATCH + 16u * (uint32_t)k, 0, 0); }
    for (int i = 0; i < 16; i++) data(i, (uint16_t)(1600 + 40 * i));
}

int main(void)
{
    /* 1. A node goes silent: forgotten after one hour, exactly once: out of the node table and the tree */
    start(1000u, false);
    CHECK(used() == 16 && in_tree() == 16 && g.timers.h.n == 20);
    for (int m = 0; m < 75; m++) {                 /* 75 minutes: every node but node 3 sends every 5 minutes */
        if (m % 5 == 0) for (int i = 0; i < 16; i++) if (i != 3) data(i, (uint16_t)(1600 + 40 * i));
        run(MIN);
        if (m == 58) CHECK(count("FORGET 2F31A030") == 0);
    }
    CHECK(count("FORGET 2F31A030") == 1 && count("FORGET") == 1);
    CHECK(used() == 15 && in_tree() == 15 && g.counted == 15 && !bst_find(&g.tree, BATCH + 48u, NULL));
    { uint16_t num; CHECK(!ht_find(&g.fe.ht, BATCH + 48u, &num, NULL)); }
    CHECK(g.timers.h.n == 19);                      /* one check per node, save, report, heartbeat, minute */
    CHECK(count("REPORT") == 7);                    /* every 10 minutes */
    CHECK(fake_led_toggles >= 2u * 75u - 4u);       /* the heartbeat: one toggle every 500 ms */

    /* 2. The counter wraps: start just before 2^32; timers fire in order, once, across the wrap */
    start(0xFFFFF000u, false);
    for (int m = 0; m < 70; m++) { if (m % 5 == 0) for (int i = 0; i < 16; i++) if (i != 5) data(i, 1700); run(MIN); }
    CHECK(count("FORGET 2F31A050") == 1 && count("FORGET") == 1 && used() == 15 && in_tree() == 15);
    CHECK(count("REPORT") == 7 && g.late_max <= 1u);

    /* 3. A long `list` during a burst of packets: no packet lost, the heartbeat on time, no line dropped */
    start(5000u, false);
    fake_room = 16;                                /* the USB buffer takes only 16 bytes per pass */
    fake_out_clear(); uint32_t ok0 = g.fe.st.ok;
    const char *cmd = "list\r"; for (const char *c = cmd; *c; c++) gw_console_char(&g, *c);
    for (int i = 0; i < 16; i++) { data(i, 1800); gw_poll(&g); }   /* 16 packets while the list is written */
    run(2000);
    CHECK(g.fe.st.ok - ok0 == 16);
    CHECK(count("  2F31A") == 16 && said("LIST end, 16 nodes"));
    CHECK(g.late_max <= 1u && g.o_dropped == 0u);
    { const char *a = strstr(fake_out, "2F31A000"), *b = strstr(fake_out, "2F31A0F0"); CHECK(a && b && a < b); }   /* in ID order */
    { bool up = true; const char *p = fake_out; uint32_t prev = 0;
      while ((p = strstr(p, "  2F31A")) != NULL) { uint32_t v = 0; sscanf(p + 2, "%8x", &v); if (v <= prev) up = false; prev = v; p++; }
      CHECK(up); }
    fake_out_clear(); type("list 2f31a040 2f31a07f"); run(500);
    CHECK(count("  2F31A") == 4 && said("LIST end, 4 nodes"));
    fake_out_clear(); type("list 2f31a07f 2f31a040"); CHECK(said("usage: list"));

    /* 4. Short forms: the unique ones work; l, s, st, t and ti are refused with the matching commands */
    fake_room = 64; fake_out_clear();
    type("li"); run(300); CHECK(said("LIST end, 16 nodes"));
    fake_out_clear(); type("lo"); CHECK(said("REC "));
    fake_out_clear(); type("n 2F31A010"); CHECK(said("NODE 2F31A010 number "));
    fake_out_clear(); type("sa"); CHECK(said("SAVED"));
    fake_out_clear(); type("stat"); run(300); CHECK(said("STAT nodes 16") && said("packets ok"));
    fake_out_clear(); type("statu"); CHECK(said("STATUS up") && said("nodes 16"));
    fake_out_clear(); type("time 14:05"); CHECK(said("TIME 14:05"));
    fake_out_clear(); type("timer"); run(300); CHECK(said("TIMERS end, 20 timers"));
    fake_out_clear(); type("l");  CHECK(said("unknown or ambiguous: l (list, log)"));
    fake_out_clear(); type("s");  CHECK(said("unknown or ambiguous: s (save, stat, status)"));
    fake_out_clear(); type("st"); CHECK(said("unknown or ambiguous: st (stat, status)"));
    fake_out_clear(); type("t");  CHECK(said("unknown or ambiguous: t (time, timers)"));
    fake_out_clear(); type("ti"); CHECK(said("unknown or ambiguous: ti (time, timers)"));
    fake_out_clear(); type("saxyz"); CHECK(said("unknown or ambiguous: saxyz") && !said("SAVED"));
    fake_out_clear(); type("x"); CHECK(said("unknown or ambiguous: x") && !said("("));
    fake_out_clear(); type("lsi\b\b\bli"); run(300); CHECK(said("LIST end"));     /* backspace */

    /* 5. The node tree becomes a chain: 16 joins in increasing ID order; the save rebuilds it balanced */
    start(1000u, true);
    CHECK(gw_height(&g) == 16);
    fake_out_clear(); type("status"); CHECK(said("tree height 16"));
    fake_out_clear(); type("save"); CHECK(said("SAVED") && said("tree height 5") && gw_height(&g) == 5);
    fake_out_clear(); type("status"); CHECK(said("tree height 5"));
    { tkey_t k[16]; CHECK(tree_inorder(&g.tree, k, 16) == 16); bool up = true; for (int i = 1; i < 16; i++) if (k[i] <= k[i - 1]) up = false; CHECK(up); }
    for (int m = 0; m < 61; m++) { if (m % 5 == 0) for (int i = 0; i < 16; i++) data(i, 1700); run(MIN); }   /* the save timer rebuilds too */
    CHECK(gw_height(&g) <= 5 && used() == 16);

    /* 6. A node removed by the technician: out of the table, the tree and the heap at once; no FORGET later */
    start(1000u, false);
    fake_out_clear(); type("r 2f31a090");
    CHECK(said("REMOVED 2F31A090") && used() == 15 && in_tree() == 15 && g.counted == 15 && g.timers.h.n == 19);
    fake_out_clear(); type("remove 2f31a090"); CHECK(said("REMOVE 2F31A090 unknown"));
    fake_out_clear(); type("remove"); CHECK(said("usage: remove"));
    for (int m = 0; m < 70; m++) { if (m % 5 == 0) for (int i = 0; i < 16; i++) if (i != 9) data(i, 1700); run(MIN); }
    CHECK(count("FORGET") == 0 && used() == 15);
    send(PKT_JOIN, BATCH + 0x90u, 0, 0);           /* it joins again: back in the tree, with a new check */
    CHECK(used() == 16 && in_tree() == 16 && g.timers.h.n == 20);

    /* 7. A moisture value out of range goes into the last bin; stat still counts every node */
    start(1000u, false);
    data(0, 65000u); data(1, 4095u);
    { uint16_t n0, n1; CHECK(ht_find(&g.fe.ht, BATCH, &n0, NULL) && ht_find(&g.fe.ht, BATCH + 16u, &n1, NULL));
      CHECK(g.bin[n0] == 63 && g.bin[n1] == 63 && g.counted == 16); }
    fake_out_clear(); type("stat"); run(300); CHECK(said("STAT nodes 16"));
    { uint32_t c = 0; for (int b = 0; b < 64; b++) c += fen_prefix(&g.field, (uint16_t)(b + 1)) - fen_prefix(&g.field, (uint16_t)b); CHECK(c == 16); }

    /* 8. The median, the driest 10 % and the alarm against a sort, 200 rounds of 16 random values */
    start(1000u, false);
    { uint16_t v[16]; uint32_t q = 3u;
      for (int round = 0; round < 200; round++) {
          for (int i = 0; i < 16; i++) { q = q * 1664525u + 1013904223u; v[i] = (uint16_t)(900u + (q >> 16) % 1600u); data(i, v[i]); }
          uint8_t b[16]; for (int i = 0; i < 16; i++) b[i] = (uint8_t)(v[i] >> 6);
          for (int i = 1; i < 16; i++) for (int j = i; j > 0 && b[j] < b[j - 1]; j--) { uint8_t t = b[j]; b[j] = b[j - 1]; b[j - 1] = t; }
          CHECK(gw_percentile_bin(&g, 50u) == b[7] && gw_percentile_bin(&g, 10u) == b[1]);   /* ranks 8 and 2 of 16 */
          CHECK(g.alarm == (b[1] < DRY_BIN));
      } }

    /* 9. The alarm: on once when the field dries, off once when it is watered; no line in between */
    start(1000u, false);
    fake_out_clear();
    for (int step = 0; step < 40; step++) for (int i = 0; i < 16; i++) data(i, (uint16_t)(2000 - 25 * step));   /* down to raw 1025 */
    CHECK(count("ALARM the driest 10 % are below") == 1 && g.alarm);
    for (int i = 0; i < 16; i++) data(i, 2200);
    CHECK(count("ALARM over") == 1 && !g.alarm && count("ALARM") == 2);

    /* 10. The driest reading of the last hour against the lows of each minute, kept in the harness */
    start(1000u, false);
    { static uint16_t low[400]; uint32_t q = 9u; int minutes = 0; uint16_t cur = 0xFFFFu;
      uint32_t next_minute = g.timers.h.a[g.timers.pos[T_MINUTE]].deadline;
      for (int m = 0; m < 300; m++) {
          for (int k = 0; k < 4; k++) {                /* 4 packets in each minute, at random nodes */
              q = q * 1664525u + 1013904223u; int i = (int)((q >> 8) % 16u); uint16_t v = (uint16_t)(900u + (q >> 16) % 2000u);
              data(i, v); if (v < cur) cur = v;
          }
          run(next_minute - fake_ms + 1u);             /* past the end of the minute */
          next_minute += MIN;
          low[minutes++] = cur; cur = 0xFFFFu;
          uint16_t want = 0xFFFFu; for (int j = minutes - 1; j >= 0 && j >= minutes - 60; j--) if (low[j] < want) want = low[j];
          CHECK(gw_driest_hour(&g) == want);
      } }
    fake_out_clear(); type("stat"); run(300); CHECK(said("driest reading of the last hour: raw"));

    printf("field statistics harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(gw_t) = %zu bytes: front end %zu, timers %zu, tree %zu, Fenwick %zu, segment tree %zu, the rest %zu\n", sizeof g, sizeof g.fe,
           sizeof g.timers, sizeof g.tree, sizeof g.field, sizeof g.dry,
           sizeof g - sizeof g.fe - sizeof g.timers - sizeof g.tree - sizeof g.field - sizeof g.dry);
    return fail ? 1 : 0;
}
