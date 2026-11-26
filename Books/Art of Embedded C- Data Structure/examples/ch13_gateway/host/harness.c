/* Chapter 13 — the integration harness: the whole gateway on the PC, through its fake port and its two interrupt
 * entry points. One group of tests per chapter whose part joined the gateway, each on the integrated firmware.
 * Bench time: one minute = 1 000 ms.
 *   cd examples/ch13_gateway/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src -I. harness.c io_fake.c \
 *       irq_model.c ../gateway/src/[a-z]*.c -o h && ./h
 */
#include <stdio.h>
#include <string.h>
#include "io_fake.h"

static int pass, fail;
#define CHECK(c) do { if (c) pass++; else { fail++; printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)
#define MIN 1000u
#define BATCH 0x2F31A000u

static gw_t g;
static uint16_t seq[16];

static void tick(void) { fake_ms++; gw_isr_tick(&g); }
static void gw_isr_tick_model(void) { gw_isr_tick(&g); }   /* the tick interrupt, for the model of Chapter 4 */
static void run(uint32_t ms) { for (uint32_t t = 0; t < ms; t++) { tick(); gw_poll(&g); } }   /* one pass per ms */
static void bytes(const uint8_t *p, uint32_t n) { for (uint32_t i = 0; i < n; i++) gw_isr_radio_byte(&g, p[i]); }

static uint8_t build(uint8_t *p, uint8_t type, uint32_t id, uint16_t s, const uint8_t *pay, uint8_t len)
{
    p[0] = type; p[1] = (uint8_t)id; p[2] = (uint8_t)(id >> 8); p[3] = (uint8_t)(id >> 16); p[4] = (uint8_t)(id >> 24);
    p[5] = (uint8_t)s; p[6] = (uint8_t)(s >> 8); p[7] = len;
    if (len) memcpy(p + 8, pay, len);
    pkt_put_crc(p, (uint8_t)(PKT_HDR + len));
    return (uint8_t)(PKT_HDR + len + 2u);
}
static void send_raw(uint8_t type, uint32_t id, uint16_t s, const uint8_t *pay, uint8_t len)
{
    uint8_t p[PKT_MAX]; uint8_t n = build(p, type, id, s, pay, len);
    bytes(p, n);
    run(5u);                                       /* a pause of 5 ms: the next packet starts clean */
}
static void data_seq(int i, uint16_t s, uint16_t mean)
{
    uint8_t pay[7] = { (uint8_t)mean, (uint8_t)(mean >> 8), (uint8_t)(mean - 3u), (uint8_t)((mean - 3u) >> 8),
                       (uint8_t)(mean + 4u), (uint8_t)((mean + 4u) >> 8), 1 };
    send_raw(PKT_DATA, BATCH + 16u * (uint32_t)i, s, pay, 7);
}
static void data(int i, uint16_t mean) { data_seq(i, ++seq[i], mean); }
static void join(int i) { send_raw(PKT_JOIN, BATCH + 16u * (uint32_t)i, 0, NULL, 0); }
static void nbr(uint32_t id, uint32_t heard)
{
    uint8_t pay[12] = { 0 };
    for (int b = 0; b < 4; b++) pay[b] = (uint8_t)(heard >> (8 * b));
    send_raw(PKT_NBR, id, 0, pay, 12);
}
static void type(const char *s) { while (*s) gw_console_char(&g, *s++); gw_console_char(&g, '\r'); run(60); }
static bool said(const char *s) { return strstr(fake_out, s) != NULL; }
static bool up(const char *s) { return strstr(fake_up, s) != NULL; }
static int count(const char *s) { int n = 0; for (const char *p = fake_out; (p = strstr(p, s)) != NULL; p++) n++; return n; }

static void start(uint32_t t0, int n_nodes)
{
    fake_reset(t0); memset(seq, 0, sizeof seq);
    irq_model_reset(NULL, 0, 0);
    CHECK(gw_init(&g, &io_fake, MIN) == -1);
    for (int i = 0; i < n_nodes; i++) join(i);
    for (int i = 0; i < n_nodes; i++) data(i, (uint16_t)(1600 + 40 * i));
}

int main(void)
{
    /* ---- Chapter 8, 10: joins, the list in ID order, the uplink ---- */
    start(1000u, 16);
    CHECK(up("ACK 2F31A000 0") && up("ACK 2F31A0F0 15") && g.fe.st.ok == 16u);
    fake_out_clear(); type("list");
    CHECK(said("2F31A000  node 0") && said("2F31A0F0  node 15") && said("LIST end, 16 nodes"));
    CHECK(strstr(fake_out, "2F31A010") < strstr(fake_out, "2F31A020"));            /* ID order */
    join(16);                                                                         /* the 17th node */
    CHECK(up("NAK 2F31A100") && g.fe.st.table_full == 1u);
    { uint8_t p[PKT_MAX]; uint8_t n = build(p, PKT_DATA, BATCH, 99, (const uint8_t *)"\1\2\3\4\5\6\7", 7);
      p[9] ^= 0x40u; bytes(p, n); run(5); CHECK(g.fe.st.bad_crc == 1u); }            /* one bit flipped on the air */

    /* ---- Chapter 2: the duplicate window keeps late packets, drops repeats; heard ---- */
    uint32_t ok0 = g.fe.st.ok;
    data_seq(3, 10, 1700); data_seq(3, 8, 1700); data_seq(3, 8, 1700); data_seq(3, 9, 1700);
    CHECK(g.fe.st.ok - ok0 == 3u && g.fe.st.late == 2u && g.fe.st.repeat == 1u);
    data_seq(3, 20, 1700);                                                           /* 11..19 not received */
    CHECK(seqwin_holes(&g.fe.node[3].win) == 15u);                                 /* 2..7 and 11..19: may still come late */
    fake_out_clear(); type("heard");
    CHECK(said("HEARD 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15; not yet -"));
    run(10u * MIN);                                                                  /* a report; a new period */
    CHECK(said("REPORT nodes 16, heard 16"));
    fake_out_clear(); data(5, 1800); type("heard");
    CHECK(said("HEARD 5; not yet 0 1 2 3 4 6"));

    /* ---- Chapter 5: the ring overflows in a burst; one event; the damaged packet is cut, the next is whole ---- */
    { uint8_t burst[100]; for (int i = 0; i < 100; i++) burst[i] = (uint8_t)i;
      uint32_t ok1 = g.fe.st.ok;
      bytes(burst, 100);                             /* 100 bytes before the main loop runs: 64 fit */
      run(5); data(6, 1800);
      CHECK(g.rx.drops == 36u && g.fe.st.ok - ok1 == 1u);
      fake_out_clear(); type("log rx");
      CHECK(count("ring full") == 1 && said("EV lost 0")); }

    /* ---- Chapter 7: hold fills the pool; 8 blocks wait, the rest are counted; nothing leaks ---- */
    { uint32_t ok2 = g.fe.st.ok; type("hold 3000");
      for (int i = 0; i < 10; i++) data(i, 1800);
      CHECK(rx_waiting(&g.rx) == 8u && g.rx.pool_full == 2u && g.rx.pool.free_min == 0u);
      run(3000);
      CHECK(g.fe.st.ok - ok2 == 8u && rx_waiting(&g.rx) == 0u && g.rx.pool.free_now == POOL_BLOCKS); }

    /* ---- Chapter 3: the box temperature: the NTC table, the last hour, readings outside the table ---- */
    fake_box_adc = 2048;                           /* 25.0 degC in the table */
    run(3u * MIN);
    fake_out_clear(); type("temp");
    CHECK(said("TEMP now 25.0 C") && said("out of range 0"));
    fake_box_adc = 4000; run(MIN);                 /* above the table: a broken sensor */
    fake_out_clear(); type("temp");
    CHECK(said("out of range 1") && said("now 25.0 C"));
    fake_box_adc = 2048;

    /* ---- Chapter 6 and 11: the settings drive the alarm; undo; show ---- */
    fake_out_clear(); type("set alarm.level 40");
    CHECK(said("SET alarm.level = 40"));
    data(0, 1650);                                 /* bin 25 < 40: the driest 10 % are below the new level */
    CHECK(said("ALARM the driest 10 % are below bin 40") && g.alarm);
    fake_out_clear(); type("undo");
    CHECK(said("UNDO alarm.level = 20"));
    data(0, 1650);
    CHECK(said("ALARM over") && !g.alarm);
    fake_out_clear(); type("sh");                  /* a short form: show */
    CHECK(count(" = ") == 6 && said("node.timeout = 60"));
    fake_out_clear(); type("st");                  /* stat and status: ambiguous */
    CHECK(said("unknown or ambiguous: st (stat, status)"));
    fake_out_clear(); type("stat");
    CHECK(said("STAT field: nodes 16") && said("receive: bytes") && said("mesh: rebuilds") && said("console: lines dropped 0"));

    /* ---- Chapter 6: the dry-spell watch on the reference sensor ---- */
    fake_out_clear();
    fake_moisture = 1500; run(15u * MIN);          /* 15 minutes drier than everything before ... */
    fake_moisture = 2500; run(2u * MIN);           /* ... ended by a wetter reading */
    CHECK(said("SPELL ") && said(" or drier for "));

    /* ---- Chapter 12: 'N' reports, routes, a cut, the field without the cut nodes ---- */
    fake_out_clear();
    nbr(FE_GW_ID, 1u << 0);                        /* GW - 0 - 1 - 2 - 3, every link confirmed both ways */
    nbr(BATCH + 0u, (1u << 16) | (1u << 1)); nbr(BATCH + 16u, (1u << 0) | (1u << 2));
    nbr(BATCH + 32u, (1u << 1) | (1u << 3)); nbr(BATCH + 48u, 1u << 2);
    run(MIN);
    CHECK(g.fe.st.mesh == 5u && (g.mesh.reached & 0xFu) == 0xFu && said("JOINED"));
    fake_out_clear(); type("mesh route 3");
    CHECK(said("ROUTE 3 2 1 0 GW"));
    uint8_t counted0 = g.counted;
    fake_out_clear();
    nbr(BATCH + 16u, 1u << 0); nbr(BATCH + 32u, 1u << 3);   /* the link 1 - 2 is gone */
    run(MIN);
    CHECK(said("CUT 2 3") && said("FIELD without 2 node(s) cut off") && g.counted == counted0 - 2u);
    fake_out_clear(); type("mesh why");
    CHECK(said("ALARM based on"));
    fake_out_clear(); type("list 2F31A020 2F31A030");
    CHECK(said("2F31A020  node 2") && said("CUT OFF") && said("LIST end, 2 nodes"));
    data(2, 1900);                                 /* a packet from node 2 comes through: it counts again */
    CHECK(g.counted == counted0 - 1u);

    /* ---- the console: a long answer at 64 bytes per pass loses no line ---- */
    fake_out_clear(); type("mesh"); run(200);
    CHECK(count("NODE ") >= 5 && said("MESH one-way") && g.o_dropped == 0u);

    /* ---- Chapter 9 and 6: node.timeout drives the silence check ---- */
    start(5000u, 4);
    type("set node.timeout 5");
    for (int m = 0; m < 12; m++) { for (int i = 0; i < 4; i++) if (i != 2) data(i, 1700); run(MIN); }
    CHECK(count("FORGET 2F31A020") == 1 && count("FORGET") == 1 && g.counted == 3u && g.late_max <= 1u);

    /* ---- Chapter 4 and 9: the clocks wrap; the 64-bit uptime does not ---- */
    start(0xFFFFF000u, 4);
    g.uptime.lo = 0xFFFFFF00u;                     /* the tick counter 256 ms before 2^32 ms */
    irq_model_reset(gw_isr_tick_model, 1, 1);      /* the tick interrupt at every PREEMPT point of ms64_read */
    uint64_t a = gw_uptime_ms(&g); run(1000); uint64_t b = gw_uptime_ms(&g);
    irq_model_reset(NULL, 0, 0);
    CHECK(b > a && b >= 0x100000000ull && g.uptime.hi == 1u);
    for (int m = 0; m < 8; m++) { for (int i = 0; i < 4; i++) data(i, 1700); run(MIN); }
    CHECK(count("REPORT") == 0 && g.late_max <= 1u);   /* report.period 10: none yet, timers on time across 2^32 */
    run(3u * MIN);
    CHECK(count("REPORT") == 1);

    /* ---- the budget ---- */
    printf("gateway integration harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(gw_t) = %zu bytes on this PC: rx %zu, front end %zu, timers %zu, tree %zu, field %zu, mesh %zu, settings %zu, box %zu, console %zu\n",
           sizeof g, sizeof g.rx, sizeof g.fe, sizeof g.timers, sizeof g.tree, sizeof g.field + sizeof g.dry, sizeof g.mesh,
           sizeof g.cfg, sizeof g.box, sizeof g.obuf);
    return fail != 0;
}
