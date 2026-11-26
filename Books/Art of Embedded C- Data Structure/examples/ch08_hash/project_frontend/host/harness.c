/* Chapter 8 project — the host harness of the packet front end. One test per item of "What can go wrong".
 *   cd examples/ch08_hash/project_frontend/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src \
 *       harness.c io_fake.c ../gateway/src/frontend.c ../gateway/src/hashcrc.c ../gateway/src/crc16_table.c -o h && ./h
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "frontend.h"
#include "io_fake.h"

static int pass, fail;
#define CHECK(c) do { if (c) pass++; else { fail++; if (fail <= 8) printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)

#define BATCH 0x2F31A000u                      /* node IDs of one production batch: BATCH + 16 * i */
static uint32_t rs = 7u;
static uint32_t rnd(void) { rs = rs * 1664525u + 1013904223u; return rs >> 8; }

static uint8_t make(uint8_t *p, uint8_t type, uint32_t id, uint16_t seq, uint16_t mean)   /* returns the length */
{
    p[0] = type; p[1] = (uint8_t)id; p[2] = (uint8_t)(id >> 8); p[3] = (uint8_t)(id >> 16); p[4] = (uint8_t)(id >> 24);
    p[5] = (uint8_t)seq; p[6] = (uint8_t)(seq >> 8);
    uint8_t len = 0;
    if (type == PKT_DATA) {
        len = 7;
        uint16_t v[3] = { mean, (uint16_t)(mean - 3u), (uint16_t)(mean + 4u) };
        for (int i = 0; i < 3; i++) { p[8 + 2 * i] = (uint8_t)v[i]; p[9 + 2 * i] = (uint8_t)(v[i] >> 8); }
        p[14] = 1;
    }
    p[7] = len;
    pkt_put_crc(p, (uint8_t)(PKT_HDR + len));
    return (uint8_t)(PKT_HDR + len + 2u);
}

static fe_t g;
static void send(uint8_t type, uint32_t id, uint16_t seq, uint16_t mean)
{
    uint8_t p[PKT_MAX]; uint8_t n = make(p, type, id, seq, mean);
    fe_packet(&g, p, n);
}
static void feed(const uint8_t *p, uint8_t n) { for (uint8_t i = 0; i < n; i++) fe_feed(&g, p[i]); }

int main(void)
{
    /* 1. first start: both rows erased, no configuration; 16 nodes join, the 17th gets NAK */
    fake_reset();
    CHECK(fe_init(&g, &io_fake) == -1);
    for (uint32_t i = 0; i < 16; i++) {
        send(PKT_JOIN, BATCH + 16u * i, 0, 0);
        char want[32]; snprintf(want, sizeof want, "ACK %08X %u", BATCH + 16u * i, i);
        CHECK(strcmp(fake_last(), want) == 0);
    }
    send(PKT_JOIN, BATCH + 16u * 16u, 0, 0);
    CHECK(strncmp(fake_last(), "NAK", 3) == 0 && g.st.table_full == 1u && g.st.joined == 16u);
    send(PKT_JOIN, BATCH + 16u * 5u, 0, 0);                              /* a node that joins again: same number */
    CHECK(strcmp(fake_last(), "ACK 2F31A050 5") == 0 && g.st.joined == 16u);

    /* 2. a data packet becomes one record line */
    send(PKT_DATA, BATCH + 16u * 3u, 17, 1804);
    CHECK(strcmp(fake_last(), "REC 3 17 1804 1801 1808 1") == 0 && g.st.ok == 1u);

    /* 3. repeats and the wrap of the sequence number */
    int before = fake_nlines;
    send(PKT_DATA, BATCH + 16u * 3u, 17, 1804);                          /* the same packet again */
    send(PKT_DATA, BATCH + 16u * 3u, 12, 1804);                          /* an older one */
    CHECK(g.st.repeat == 2u && fake_nlines == before);
    send(PKT_DATA, BATCH + 16u * 4u, 65535u, 1800); send(PKT_DATA, BATCH + 16u * 4u, 0, 1800);
    CHECK(g.st.ok == 3u && g.st.repeat == 2u);                           /* 65535 -> 0 is new */

    /* 4. unknown node (another gateway), unknown type, bad length */
    send(PKT_DATA, 0x7A0019C4u, 1, 1800);
    CHECK(g.st.unknown_node == 1u);
    { uint8_t p[PKT_MAX]; uint8_t n = make(p, 'Q', BATCH, 1, 0); fe_packet(&g, p, n); CHECK(g.st.unknown_type == 1u); }

    /* 5. damaged packets: every single flipped bit of a data packet is caught by the CRC */
    {
        uint8_t p[PKT_MAX]; uint8_t n = make(p, PKT_DATA, BATCH + 16u * 7u, 500, 1700);
        uint32_t ok0 = g.st.ok, bad0 = g.st.bad_crc;
        for (int b = 0; b < n * 8; b++) { p[b / 8] ^= (uint8_t)(1u << (b % 8)); fe_packet(&g, p, n); p[b / 8] ^= (uint8_t)(1u << (b % 8)); }
        CHECK(g.st.ok == ok0 && g.st.bad_crc == bad0 + (uint32_t)n * 8u);
    }

    /* 6. the byte stream: a lost byte, then a pause, then a good packet */
    {
        uint8_t p[PKT_MAX]; uint8_t n = make(p, PKT_DATA, BATCH + 16u * 8u, 9, 1750);
        uint32_t ok0 = g.st.ok;
        feed(p, 5); feed(p + 6, (uint8_t)(n - 6));                       /* byte 5 lost: too short, no packet yet */
        fake_ms += 10u;                                                  /* a pause: the next byte starts a new packet */
        feed(p, n);
        CHECK(g.st.ok == ok0 + 1u && g.st.bad_len >= 1u);
        uint8_t q[PKT_MAX]; memcpy(q, p, n); q[7] = 200;                 /* a length byte that is too large */
        uint32_t bl = g.st.bad_len; fake_ms += 10u; feed(q, 8); CHECK(g.st.bad_len == bl + 1u && g.n == 0u);
    }

    /* 7. a restart: the list of nodes comes back from flash */
    {
        int copy = fe_init(&g, &io_fake);
        CHECK(copy == 1);                                                /* 16 saves: A, B, A, ... the 16th is in B */
        int found = 0; for (uint32_t i = 0; i < 16; i++) { uint16_t v; found += ht_find(&g.ht, BATCH + 16u * i, &v, NULL) && v == i; }
        CHECK(found == 16 && g.cfg_seq == 16u);
    }

    /* 8. a power cut during a save, at 60 places in the row: the restart always finds a valid list */
    for (int t = 0; t < 60; t++) {
        fake_reset(); fake_ms = 0u;
        CHECK(fe_init(&g, &io_fake) == -1);
        for (uint32_t i = 0; i < 4; i++) send(PKT_JOIN, BATCH + 16u * i, 0, 0);           /* 4 saves: A B A B */
        fake_cut_after = (int)(rnd() % CFG_ROW);
        send(PKT_JOIN, BATCH + 16u * 4u, 0, 0);                                          /* this save is cut */
        int copy = fe_init(&g, &io_fake);
        uint16_t v;
        bool has4 = ht_find(&g.ht, BATCH + 16u * 3u, &v, NULL);
        CHECK(copy >= 0 && has4);                                        /* at least the list before the cut */
    }

    /* 9. both copies damaged: start with an empty list, and say so */
    fake_reset(); for (uint32_t i = 0; i < 3; i++) send(PKT_JOIN, BATCH + 16u * i, 0, 0);
    fake_flash[0][9] ^= 1u; fake_flash[1][9] ^= 1u;
    CHECK(fe_init(&g, &io_fake) == -1 && g.ht.count == 0u);

    /* 10. silent nodes are forgotten: tombstones, then a rebuild; the others are still found */
    fake_reset(); CHECK(fe_init(&g, &io_fake) == -1);
    for (uint32_t i = 0; i < 16; i++) send(PKT_JOIN, BATCH + 16u * i, 0, 0);
    fake_ms = 100000u;
    for (uint32_t i = 0; i < 16; i += 2) send(PKT_HELLO, BATCH + 16u * i, 0, 0);       /* the even nodes are alive */
    fake_ms = 200000u;
    fe_forget_silent(&g, 150000u);                                       /* the odd nodes: silent for 200 s */
    CHECK(g.ht.count == 8u && g.ht.deleted == 0u);                       /* 8 tombstones = 32/4: rebuilt */
    int alive = 0, gone = 0;
    for (uint32_t i = 0; i < 16; i++) { uint16_t v; bool f = ht_find(&g.ht, BATCH + 16u * i, &v, NULL); if (i % 2u == 0u) alive += f && v == i; else gone += !f; }
    CHECK(alive == 8 && gone == 8);
    send(PKT_JOIN, 0x2F31B000u, 0, 0);
    CHECK(strcmp(fake_last(), "ACK 2F31B000 1") == 0);                   /* a free number is used again */

    /* 11. 2 000 times, two nodes leave and two new ones join: every node that got ACK is still found after
     *     every rebuild; a join that finds no slot within the bound gets NAK (rare at a load of 0.5) */
    fake_reset(); CHECK(fe_init(&g, &io_fake) == -1);
    uint32_t ids[16]; bool acked[16]; int lost = 0, naks = 0;
    for (uint32_t i = 0; i < 16; i++) { ids[i] = rnd() * 2654435761u; send(PKT_JOIN, ids[i], 0, 0); acked[i] = fake_last()[0] == 'A'; }
    for (int cyc = 0; cyc < 2000; cyc++) {
        fake_ms += 1000u;
        uint32_t a = rnd() % 16u, b = (a + 1u + rnd() % 15u) % 16u;
        for (uint32_t i = 0; i < 16; i++) if (i != a && i != b) send(PKT_HELLO, ids[i], 0, 0);
        fake_ms += 1000u;
        fe_forget_silent(&g, 1500u);                                     /* a and b: silent for 2 s */
        ids[a] = rnd() * 2654435761u; send(PKT_JOIN, ids[a], 0, 0); acked[a] = fake_last()[0] == 'A'; naks += !acked[a];
        ids[b] = rnd() * 2654435761u; send(PKT_JOIN, ids[b], 0, 0); acked[b] = fake_last()[0] == 'A'; naks += !acked[b];
        for (uint32_t i = 0; i < 16; i++) { uint16_t v; if (acked[i]) lost += !ht_find(&g.ht, ids[i], &v, NULL); }
    }
    printf("2 000 leave/join cycles: %d joins of 4 032 got NAK, no node lost\n", naks);
    CHECK(lost == 0);                                                    /* the rebuild never loses a node */
    CHECK(naks == (int)g.st.table_full && naks < 40);                    /* every failed join is reported */

    /* 12. 10 000 packets with 1 % damaged, 5 % from other gateways, 3 % repeats: the counters agree */
    fake_reset(); CHECK(fe_init(&g, &io_fake) == -1);
    for (uint32_t i = 0; i < 16; i++) send(PKT_JOIN, BATCH + 16u * i, 0, 0);
    uint32_t want_ok = 0, want_bad = 0, want_unk = 0, want_rep = 0; uint16_t seq[16] = {0};
    for (int k = 0; k < 10000; k++) {
        uint32_t r = rnd() % 100u, i = rnd() % 16u;
        uint8_t p[PKT_MAX], n;
        if (r < 5u) { n = make(p, PKT_DATA, 0x7A000000u + rnd() % 1000u, 1, 1800); want_unk++; }
        else if (r < 8u && seq[i] > 0u) { n = make(p, PKT_DATA, BATCH + 16u * i, seq[i], 1800); want_rep++; }
        else { n = make(p, PKT_DATA, BATCH + 16u * i, ++seq[i], (uint16_t)(1700u + r)); want_ok++;
               if (r >= 99u) { p[rnd() % n] ^= (uint8_t)(1u << (rnd() % 8u)); want_ok--; want_bad++; seq[i]--; } }
        fake_ms += 5u; feed(p, n);
    }
    CHECK(g.st.ok == want_ok && g.st.unknown_node == want_unk && g.st.repeat == want_rep);   /* no damaged packet passes */
    CHECK(g.st.bad_crc + g.st.bad_len >= want_bad && g.st.bad_crc + g.st.bad_len <= 2u * want_bad);   /* a damaged length byte can split one packet into two failures */
    printf("sent: %u good, %u damaged, %u from other gateways, %u repeats\n", want_ok, want_bad, want_unk, want_rep);
    fe_put_stats(&g);
    printf("%s\n", fake_last());

    printf("packet front end harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(fe_t) = %zu bytes (node table %zu, node records %zu)\n", sizeof(fe_t), sizeof(ht_t), sizeof g.node);
    return fail ? 1 : 0;
}
