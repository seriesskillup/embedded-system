/* Chapter 8 — host-test.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_hashcrc.c hashcrc.c crc16_table.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashcrc.h"

static int g_calls; static uint8_t g_last;
static void h_led(const uint8_t *a, uint8_t n) { (void)a; (void)n; g_calls++; g_last = 'L'; }

int main(void)
{
    srand(7);
    /* §8.2 dispatch */
    pkt_fn table[256] = {0};
    table[PKT_DATA] = h_led;
    const uint8_t pd[1] = { PKT_DATA }, pq[1] = { 'Q' };
    assert(dispatch(table, pd, 1) && g_calls == 1 && g_last == 'L');
    assert(!dispatch(table, pq, 1));

    /* wrap-safe sequence numbers */
    uint16_t last = 65534u;
    assert(seq_is_new(&last, 65535u) && last == 65535u);
    assert(seq_is_new(&last, 0u) && last == 0u);          /* across the wrap */
    assert(!seq_is_new(&last, 0u) && !seq_is_new(&last, 65535u));   /* repeat, older */

    /* §8.3 known FNV-1a value */
    assert(fnv1a32("a", 1) == 0xE40C292Cu);
    assert(hash_mul32(0u, 6) == 0u && hash_mul32(0xFFFFFFFFu, 6) < 64u);

    /* §8.4 open addressing against a reference list, with inserts and removes */
    for (int trial = 0; trial < 2000; trial++) {
        ht_t t; ht_init(&t);
        uint32_t keys[64]; uint16_t vals[64]; bool live[64]; int nk = 0;
        for (int op = 0; op < 200; op++) {
            int r = rand() % 3;
            if (r < 2 && nk < 60) {
                uint32_t k = (uint32_t)rand() * 7919u; uint16_t v = (uint16_t)rand();
                bool present = false; for (int i = 0; i < nk; i++) if (live[i] && keys[i] == k) present = true;
                ht_status st = ht_insert(&t, k, v);
                if (present) assert(st == HT_EXISTS);
                else if (st == HT_OK) { keys[nk] = k; vals[nk] = v; live[nk] = true; nk++; }
                else assert(st == HT_FULL_PROBE);
            } else if (nk > 0) {
                int i = rand() % nk;
                if (live[i]) { assert(ht_remove(&t, keys[i])); live[i] = false; }
            }
            int used = 0, del = 0;
            for (unsigned q = 0; q < HT_SIZE; q++) { used += t.slot[q].state == HT_USED; del += t.slot[q].state == HT_DELETED; }
            assert(used == t.count && del == t.deleted);
            for (int i = 0; i < nk; i++) {
                uint16_t v; bool f = ht_find(&t, keys[i], &v, NULL);
                assert(f == live[i]); if (f) assert(v == vals[i]);
            }
        }
    }

    /* §8.1.3 check values: "123456789" */
    const uint8_t msg[] = "123456789";
    assert(crc16_ccitt_bitwise(msg, 9) == 0x29B1u);                 /* CRC-16/CCITT-FALSE check value */
    uint16_t tab[256]; crc16_ccitt_make_table(tab);
    assert(crc16_ccitt_table(tab, msg, 9) == 0x29B1u);
    assert(memcmp(tab, crc16_table, sizeof tab) == 0);           /* the flash table is right */
    uint8_t one = 0x31; assert(crc16_ccitt_bitwise(&one, 1) == 0xC782u);   /* Table 7.x */
    uint8_t pkt[PKT_MAX] = { PKT_DATA, 0x40, 0xA0, 0x31, 0x2F, 17, 0, 7, 0x0C, 0x07, 0x09, 0x07, 0x0E, 0x07, 1 };
    pkt_put_crc(pkt, 15); assert(pkt_crc_ok(pkt, 17));
    assert(pkt_id(pkt) == 0x2F31A040u && pkt_seq(pkt) == 17u);
    for (int b = 0; b < 17 * 8; b++) { pkt[b / 8] ^= (uint8_t)(1u << (b % 8)); assert(!pkt_crc_ok(pkt, 17)); pkt[b / 8] ^= (uint8_t)(1u << (b % 8)); }
    assert(!pkt_crc_ok(pkt, 5));
    for (int trial = 0; trial < 2000; trial++) {
        uint8_t d[64]; size_t n = (size_t)(rand() % 64);
        for (size_t i = 0; i < n; i++) d[i] = (uint8_t)rand();
        assert(crc16_ccitt_bitwise(d, n) == crc16_ccitt_table(tab, d, n));
        uint8_t s = sum8(d, n), total = s; for (size_t i = 0; i < n; i++) total = (uint8_t)(total + d[i]);
        assert(total == 0u);
    }
    assert(fletcher16((const uint8_t *)"abcde", 5) == 0xC8F0u);        /* known value */
    assert(fletcher16((const uint8_t *)"abcdef", 6) == 0x2057u);
    assert(parity8(0x07) == 1u && parity8(0x03) == 0u);
    puts("ch08 tests: all passed");
    return 0;
}
