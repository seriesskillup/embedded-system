/* Chapter 2 project — the host harness of the node bit sets.
 * One test per item of "What can go wrong" (§2.7). Bench time: one minute = 1 000 ms.
 *   cd examples/ch02_bits/project_heard/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
 *       ../gateway/src/nodes.c ../gateway/src/bits.c -o h && ./h
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io_fake.h"

static int pass, fail;
#define CHECK(c) do { if (c) pass++; else { fail++; if (fail <= 10) printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)
#define MIN 1000u

static nodes_t g;
static void run(uint32_t ms) { for (uint32_t t = 0; t < ms; t++) { fake_ms++; nodes_tick_isr(&g); nodes_poll(&g); } }
static int count(const char *s) { int n = 0; for (const char *p = fake_out; (p = strstr(p, s)) != NULL; p++) n++; return n; }
static void send(char type, unsigned node, uint16_t seq)
{
    uint8_t p[PKT_MAX]; uint32_t id = BATCH + 16u * node; uint8_t len = (type == 'D') ? 7u : 0u;
    p[0] = (uint8_t)type; p[1] = (uint8_t)id; p[2] = (uint8_t)(id >> 8); p[3] = (uint8_t)(id >> 16); p[4] = (uint8_t)(id >> 24);
    p[5] = (uint8_t)seq; p[6] = (uint8_t)(seq >> 8); p[7] = len;
    for (uint8_t i = 0; i < len + 2u; i++) p[8 + i] = (uint8_t)(i * 37u + seq);
    fake_radio(p, 8u + len + 2u); run(5);
}
static void reset(uint32_t ms) { fake_reset(ms); nodes_init(&g, &io_fake, MIN); }

int main(void)
{
    /* 1. One node joins and sends: known and heard */
    reset(0u);
    send('J', 3, 0); send('D', 3, 100);
    CHECK(g.known == (1u << 3) && g.heard == (1u << 3) && g.n_new == 1u);

    /* 2. A repeat is dropped, a late packet is used, a gap is counted as lost only when it leaves the window */
    send('D', 3, 100);  CHECK(g.n_dup == 1u);
    send('D', 3, 102);  send('D', 3, 101);  CHECK(g.n_late == 1u && g.n_new == 2u && g.n_lost == 0u);
    send('D', 3, 106);  CHECK(seqwin_holes(&g.win[3]) == 3u && g.n_lost == 0u);      /* 103..105: holes, not yet lost */
    send('D', 3, 170);  CHECK(g.n_lost == 3u);                                        /* they left the window */
    send('D', 3, 104);  CHECK(g.n_old == 1u);                                         /* too old now */

    /* 3. The period report: 16 known nodes, nodes 3 and 7 silent in the second period */
    reset(1000000u);
    for (unsigned k = 0; k < NODES; k++) send('J', k, 0);
    for (unsigned k = 0; k < NODES; k++) send('D', k, 1);
    run(PERIOD_MIN * MIN - (uint32_t)(fake_ms - 1000000u) + 1u);
    CHECK(count("PERIOD 1: heard 16 of 16 known; missing: none") == 1 && g.heard == 0u);
    for (unsigned k = 0; k < NODES; k++) if (k != 3 && k != 7) send('D', k, 2);
    fake_type("heard"); run(1);
    CHECK(count("HEARD 0 1 2 4 5 6 8 9 10 11 12 13 14 15; missing: 3 7") == 1);
    run(PERIOD_MIN * MIN);
    CHECK(count("PERIOD 2: heard 14 of 16 known; missing: 3 7") == 1);

    /* 4. A node that restarts: its sequence starts again at 0; after 16 rejects the window starts again */
    reset(2000000u);
    for (uint16_t s = 500; s < 520; s++) send('D', 5, s);
    for (uint16_t s = 0; s < 20; s++) send('D', 5, s);
    CHECK(g.n_resync == 1u && g.n_old == 15u && count("RESYNC node 5") == 1);
    send('D', 5, 20); CHECK(g.n_new == 20u + 5u + 1u);

    /* 5. Bad bytes and foreign IDs */
    reset(3000000u);
    { uint8_t p[12] = { 'D', 0x40, 0xA0, 0x31, 0x2F, 1, 0, 17 }; fake_radio(p, 8); run(5); }      /* length 17 */
    { uint8_t p[17] = { 'D', 0x41, 0xA0, 0x31, 0x2F, 1, 0, 7 }; fake_radio(p, 17); run(5); }      /* not a batch ID */
    { uint8_t p[17] = { 'D', 0x40, 0xA0, 0x31, 0x2F, 1, 0, 7 }; fake_radio(p, 10); run(5); }      /* cut short */
    send('D', 0, 9);
    CHECK(g.n_bad == 2u && g.n_unknown == 1u && g.n_new == 1u);

    /* 6. The clock and the tick counter: from 0xFFFFF000 ms, 30 bench minutes */
    reset(0xFFFFF000u);
    run(30u * MIN);
    CHECK(fake_led_toggles == 60u && count("PERIOD") == 6);

    /* 7. 16 nodes, 20 000 packets with repeats, late packets and losses: every different packet is used once */
    reset(4000000u); fake_out_clear(); srand(11);
    uint16_t seq[NODES] = { 0 }, last[NODES] = { 0 }; bool sent_one[NODES] = { false }; uint32_t different = 0, skipped = 0;
    for (unsigned k = 0; k < NODES; k++) send('J', k, 0);
    for (int i = 0; i < 20000; i++) {
        unsigned k = (unsigned)rand() % NODES; int r = rand() % 100;
        if (r < 3) { seq[k]++; skipped++; continue; }                               /* lost on the air */
        if (r < 8 && sent_one[k]) { send('D', k, last[k]); continue; }                  /* a repeat of the last one sent */
        if (r < 13) { send('D', k, (uint16_t)(seq[k] + 1u)); send('D', k, seq[k]); last[k] = seq[k]; seq[k] = (uint16_t)(seq[k] + 2u); different += 2; sent_one[k] = true; continue; }   /* swapped */
        last[k] = seq[k]; send('D', k, seq[k]++); different++; sent_one[k] = true;
    }
    unsigned holes = 0; for (unsigned k = 0; k < NODES; k++) holes += seqwin_holes(&g.win[k]);
    CHECK(g.n_new + g.n_late == different && g.n_resync == 0u && g.n_old == 0u);
    CHECK(g.n_lost + holes == skipped);
    printf("20 000 packets of 16 nodes: %u new, %u late, %u repeats dropped, %u lost + %u holes = %u never sent\n",
           (unsigned)g.n_new, (unsigned)g.n_late, (unsigned)g.n_dup, (unsigned)g.n_lost, holes, (unsigned)skipped);

    printf("node bit sets harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(nodes_t) = %zu bytes: windows %zu, the rest %zu\n", sizeof g, sizeof g.win, sizeof g - sizeof g.win);
    return fail ? 1 : 0;
}
