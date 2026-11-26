/* Chapter 10 project — the host harness of the node list and the service console.
 * One test per item of "What can go wrong" (§10.6), plus the commands. Bench time: one minute = 1 000 ms.
 *   cd examples/ch10_trees/project_console/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
 *       ../gateway/src/gw.c ../gateway/src/cmd_trie.c ../gateway/src/bst.c ../gateway/src/heap.c \
 *       ../gateway/src/frontend.c ../gateway/src/hashcrc.c ../gateway/src/crc16_table.c -o h && ./h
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
    CHECK(used() == 16 && in_tree() == 16 && g.timers.h.n == 19);
    for (int m = 0; m < 75; m++) {                 /* 75 minutes: every node but node 3 sends every 5 minutes */
        if (m % 5 == 0) for (int i = 0; i < 16; i++) if (i != 3) data(i, (uint16_t)(1600 + 40 * i));
        run(MIN);
        if (m == 58) CHECK(count("FORGET 2F31A030") == 0);
    }
    CHECK(count("FORGET 2F31A030") == 1 && count("FORGET") == 1);
    CHECK(used() == 15 && in_tree() == 15 && !bst_find(&g.tree, BATCH + 48u, NULL));
    { uint16_t num; CHECK(!ht_find(&g.fe.ht, BATCH + 48u, &num, NULL)); }
    CHECK(g.timers.h.n == 18);                      /* one check per node, save, report, heartbeat */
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
    fake_out_clear(); type("stat"); CHECK(said("STAT packets ok"));
    fake_out_clear(); type("statu"); CHECK(said("STATUS up") && said("nodes 16"));
    fake_out_clear(); type("time 14:05"); CHECK(said("TIME 14:05"));
    fake_out_clear(); type("timer"); run(300); CHECK(said("TIMERS end, 19 timers"));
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
    CHECK(said("REMOVED 2F31A090") && used() == 15 && in_tree() == 15 && g.timers.h.n == 18);
    fake_out_clear(); type("remove 2f31a090"); CHECK(said("REMOVE 2F31A090 unknown"));
    fake_out_clear(); type("remove"); CHECK(said("usage: remove"));
    for (int m = 0; m < 70; m++) { if (m % 5 == 0) for (int i = 0; i < 16; i++) if (i != 9) data(i, 1700); run(MIN); }
    CHECK(count("FORGET") == 0 && used() == 15);
    send(PKT_JOIN, BATCH + 0x90u, 0, 0);           /* it joins again: back in the tree, with a new check */
    CHECK(used() == 16 && in_tree() == 16 && g.timers.h.n == 19);

    printf("node list and service console harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(gw_t) = %zu bytes: front end %zu, timers %zu, tree %zu, the console and the rest %zu\n", sizeof g, sizeof g.fe,
           sizeof g.timers, sizeof g.tree, sizeof g - sizeof g.fe - sizeof g.timers - sizeof g.tree);
    return fail ? 1 : 0;
}
