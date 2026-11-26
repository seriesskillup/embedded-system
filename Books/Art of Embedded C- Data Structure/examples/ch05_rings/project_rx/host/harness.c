/* Chapter 5 project — the host harness of the receive path: the byte ring, the packets, the event log.
 * One test per item of "What can go wrong" (§5.7). Bench time: one minute = 1 000 ms.
 *   cd examples/ch05_rings/project_rx/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
 *       ../gateway/src/rxp.c ../gateway/src/rings.c -o h && ./h
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io_fake.h"

static int pass, fail;
#define CHECK(c) do { if (c) pass++; else { fail++; if (fail <= 10) printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)
#define MS 1000u

static rxp_t g;
static int count(const char *s) { int n = 0; for (const char *p = fake_out; (p = strstr(p, s)) != NULL; p++) n++; return n; }
static size_t make(uint8_t *p, uint32_t id, uint16_t seq, uint8_t len)   /* a packet of Chapter 8's layout */
{
    p[0] = 'D'; p[1] = (uint8_t)id; p[2] = (uint8_t)(id >> 8); p[3] = (uint8_t)(id >> 16); p[4] = (uint8_t)(id >> 24);
    p[5] = (uint8_t)seq; p[6] = (uint8_t)(seq >> 8); p[7] = len;
    for (uint8_t i = 0; i < len + 2u; i++) p[8 + i] = (uint8_t)(i * 37u + seq);
    return 8u + len + 2u;
}
static void hex(char *o, const uint8_t *p, size_t n)                       /* the PKT line of a packet */
{
    o += sprintf(o, "PKT %u ", (unsigned)n);
    for (size_t i = 0; i < n; i++) o += sprintf(o, "%02X", p[i]);
}
static void reset(uint64_t us) { fake_reset(us, &g); rxp_init(&g, &io_fake, MS); }

/* the stream: packets with a pause after each; the lines that must come out, in order */
static char sent[24000][64]; static int n_sent;

/* every PKT line of the output is one of the sent packets, in the same order (some may be missing) */
static int lines_ok(int *found)
{
    int k = 0, n = 0; const char *p = fake_out;
    while ((p = strstr(p, "PKT ")) != NULL) {
        const char *e = strchr(p, '\n'); size_t len = (size_t)(e - p);
        while (k < n_sent && (strlen(sent[k]) != len || strncmp(sent[k], p, len) != 0)) k++;
        if (k == n_sent) return 0;
        k++; n++; p = e;
    }
    *found = n; return 1;
}

int main(void)
{
    uint8_t p[PKT_MAX]; size_t n; char want[64]; int found;

    /* 1. One packet: in through the ring, out as one PKT line */
    reset(0u);
    n = make(p, 0x2F31A040u, 17u, 7u); fake_radio(p, n); fake_run(5 * MS);
    hex(want, p, n);
    CHECK(count(want) == 1 && g.packets == 1u && g.bytes == 17u && g.rx.wr == g.rx.rd && g.drops == 0u);

    /* 2. Short slow work: busy 5 while 26-byte packets arrive with 4 ms pauses: nothing lost */
    reset(1000000u); n_sent = 0; fake_out_clear();
    for (uint16_t s = 0; s < 30u; s++) { n = make(p, 0x2F31A040u, s, 16u); fake_radio(p, n); fake_pause(4000u); hex(sent[n_sent++], p, n); }
    for (int k = 0; k < 30; k++) { if (k % 6 == 2) fake_type("busy 5"); fake_run(7 * MS); }
    fake_run(10 * MS);
    CHECK(g.drops == 0u && g.packets == 30u && lines_ok(&found) && found == 30 && g.fill_max <= 57u);

    /* 3. Long slow work: busy 30: the ring fills, bytes are dropped and counted, one "rx full" and one "rx ok"
     *    per burst; no line is ever a mix of two packets */
    reset(5000000u); n_sent = 0; fake_out_clear();
    for (uint16_t s = 0; s < 30u; s++) { n = make(p, 0x2F31A040u, s, 16u); fake_radio(p, n); fake_pause(4000u); hex(sent[n_sent++], p, n); }
    for (int k = 0; k < 30; k++) { if (k == 5 || k == 18) fake_type("busy 30"); fake_run(7 * MS); }
    fake_run(10 * MS);
    { ev_t e[EV_N]; size_t k = ev_newest(&g.log, EV_N, e); int full = 0, ok = 0;
      for (size_t i = 0; i < k; i++) { full += e[i].code == EV_RX_FULL; ok += e[i].code == EV_RX_OK; }
      CHECK(full == 2 && ok == 2); }
    CHECK(g.drops > 0u && g.fill_max == RX_N && lines_ok(&found) && found == (int)g.packets && g.packets < 30u && g.packets >= 22u);
    CHECK(g.bytes + g.drops == 30u * 26u);
    printf("busy 30 twice in a stream of 30 packets: %u forwarded, %u bytes dropped, %u cut\n", (unsigned)g.packets, (unsigned)g.drops, (unsigned)g.cut);

    /* 4. A lost byte, a length that cannot be */
    reset(9000000u); fake_out_clear();
    n = make(p, 0x2F31A040u, 8u, 7u); fake_radio(p, n - 1u); fake_run((uint32_t)n * 87u + 5000u);   /* the CRC's last byte is lost */
    n = make(p, 0x2F31A040u, 9u, 7u); fake_radio(p, n); fake_run((uint32_t)n * 87u + 5000u); hex(want, p, n);
    CHECK(g.cut == 1u && g.packets == 1u && count(want) == 1);
    n = make(p, 0x2F31A040u, 10u, 7u); p[7] = 17u; fake_radio(p, 12u); fake_run(12u * 87u + 5000u);
    CHECK(g.bad_len == 1u && g.packets == 1u);

    /* 5. The event log: overwrite the oldest, `log` shows the newest 16, oldest first */
    reset(12000000u); fake_out_clear();
    for (int i = 0; i < 40; i++) { char c[16]; sprintf(c, "busy %d", i); fake_type(c); fake_run(100u); }
    fake_out_clear(); fake_type("log"); fake_run(100u);
    CHECK(count("LOG ") == 16 && count(" busy 24") == 1 && count(" busy 39") == 1 && count(" busy 23") == 0 && count(" boot ") == 0);
    CHECK(g.log.lost == 41u - 16u && strstr(fake_out, "busy 24") < strstr(fake_out, "busy 39"));

    /* 6. The clock wraps: from 0xFFFFF000 ms, 30 bench minutes */
    reset((uint64_t)0xFFFFF000u * 1000u); fake_out_clear();
    fake_run(30u * 1000u * MS);                                  /* 30 bench minutes: 30 s */
    CHECK(fake_led_toggles == 60u && count("REPORT") == 3);

    /* 7. 20 000 packets, random lengths and pauses, random slow work: bytes in = bytes counted + bytes dropped,
     *    and every PKT line is a sent packet, in order */
    reset(20000000u); n_sent = 0; fake_out_clear();
    srand(5); uint32_t total = 0, lines = 0; int chunk_ok = 1;
    for (int s = 0; s < 20000; s++) {
        uint8_t len = (uint8_t)(rand() % 17);
        n = make(p, 0x2F31A040u + (uint32_t)(s % 16) * 16u, (uint16_t)s, len); fake_radio(p, n); fake_pause(4000u + (uint32_t)(rand() % 6000));
        hex(sent[n_sent++], p, n); total += (uint32_t)n;
        if (s % 100 == 99) {                                        /* run the queued 100 packets, with random slow work */
            while (!fake_radio_idle()) { if (rand() % 8 == 0) { char c[16]; sprintf(c, "busy %d", rand() % 40); fake_type(c); } fake_run(5 * MS); }
            fake_run(MS);
            if (!lines_ok(&found)) chunk_ok = 0;
            lines += (uint32_t)found; n_sent = 0; fake_out_clear();
        }
    }
    fake_run(10 * MS);
    CHECK(chunk_ok && lines == g.packets && g.bytes + g.drops == total && g.drops > 0u && g.rx.wr == g.rx.rd);
    printf("20 000 packets: %u forwarded, %u cut by a hole, %u bytes dropped while the main loop was busy, ring max %u of %u\n",
           (unsigned)g.packets, (unsigned)g.cut, (unsigned)g.drops, (unsigned)g.fill_max, RX_N);

    printf("receive path harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(rxp_t) = %zu bytes: ring %zu, log %zu, the rest %zu\n", sizeof g, sizeof g.rx, sizeof g.log,
           sizeof g - sizeof g.rx - sizeof g.log);
    return fail ? 1 : 0;
}
