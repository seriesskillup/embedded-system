/* Chapter 2 — host-test of the bit sets.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_bits.c bits.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bits.h"

static uint32_t rs = 99u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

/* a slow model of the window: one bool per sequence number, the same rules */
typedef struct { uint8_t got[65536]; uint16_t head; int started, rej; } model_t;
static seq_result_t model(model_t *m, uint16_t seq, uint32_t *lost)
{
    if (!m->started) { memset(m->got, 0, sizeof m->got); for (int i = 0; i < 64; i++) m->got[(uint16_t)(seq - i)] = 1; m->head = seq; m->started = 1; m->rej = 0; return SEQ_NEW; }
    uint16_t ahead = (uint16_t)(seq - m->head);
    if (ahead != 0 && ahead < 0x8000) {
        for (uint32_t i = 1; i <= ahead; i++) {                 /* number head-63+i-1 leaves the window */
            uint16_t leaving = (uint16_t)(m->head - 64u + i);
            if (!m->got[leaving]) (*lost)++;
            m->got[leaving] = 0;
        }
        m->got[seq] = 1; m->head = seq; m->rej = 0; return SEQ_NEW;
    }
    uint16_t behind = (uint16_t)(m->head - seq);
    if (behind < 64 && !m->got[seq]) { m->got[seq] = 1; m->rej = 0; return SEQ_LATE; }
    if (++m->rej >= 16) { for (int i = 0; i < 65536; i++) m->got[i] = 0; for (int i = 0; i < 64; i++) m->got[(uint16_t)(seq - i)] = 1; m->head = seq; m->rej = 0; return SEQ_NEW; }
    return behind < 64 ? SEQ_DUP : SEQ_OLD;
}

int main(void)
{
    /* §2.1.3 */
    assert(lowest_set(0x58u) == 0x08u && clear_lowest(0x58u) == 0x50u && is_pow2(64u) && !is_pow2(72u) && !is_pow2(0u));
    for (int i = 0; i < 1000000; i++) { uint32_t x = rnd(); if (i % 3 == 0) x &= rnd(); assert(popcount_kern(x) == popcount_swar(x)); }
    for (unsigned k = 0; k < 32; k++) assert(bit_index(1u << k) == k);
    /* §2.2 */
    uint8_t out[32]; set32 s = 0x58u;
    assert(set_to_list(s, out) == 3 && out[0] == 3 && out[1] == 4 && out[2] == 6 && set_to_list(0u, out) == 0);
    assert(set_has(set_add(0u, 31), 31) && !set_has(set_del(0xFFFFFFFFu, 5), 5));
    /* §2.3 ranges against one bit at a time, every start and length in 256 bits */
    for (unsigned a = 0; a < 256; a++) for (unsigned n = 0; a + n <= 256; n++) {
        uint32_t w[8], m[8]; for (int i = 0; i < 8; i++) w[i] = m[i] = rnd();
        unsigned c = 0; for (unsigned k = a; k < a + n; k++) c += bs_test(m, k);
        assert(bs_count_range(w, a, n) == c);
        bs_set_range(w, a, n); for (unsigned k = a; k < a + n; k++) bs_set(m, k); assert(memcmp(w, m, sizeof w) == 0);
        bs_clear_range(w, a, n); for (unsigned k = a; k < a + n; k++) bs_clear(m, k); assert(memcmp(w, m, sizeof w) == 0);
    }
    /* §2.3 the window against the slow model: 300 random streams with losses, repeats, late packets and restarts */
    static model_t md;
    for (int t = 0; t < 300; t++) {
        seqwin_t w; seqwin_init(&w); md.started = 0;
        uint32_t lw = 0, lm = 0; uint16_t seq = (uint16_t)rnd(); bool rsy;
        for (int i = 0; i < 3000; i++) {
            uint32_t r = rnd() % 100u; uint16_t sq = seq;
            if (r < 70) sq = seq++;                                  /* in order */
            else if (r < 78) sq = (uint16_t)(seq - 1u - rnd() % 8u); /* a repeat or a late one */
            else if (r < 88) { seq = (uint16_t)(seq + 1u + rnd() % 5u); sq = seq++; }   /* a few lost */
            else if (r < 90) { seq = (uint16_t)(seq + 60u + rnd() % 200u); sq = seq++; } /* a long outage */
            else if (r < 91) { seq = (uint16_t)(rnd() % 50u); sq = seq++; }               /* the node restarted */
            else sq = (uint16_t)(seq - 1u - rnd() % 100u);           /* old or late */
            seq_result_t a = seqwin_check(&w, sq, &lw, &rsy), b = model(&md, sq, &lm);
            assert(a == b && lw == lm && w.head == md.head);
        }
        unsigned holes = 0; for (int i = 0; i < 64; i++) holes += !md.got[(uint16_t)(md.head - i)];
        assert(seqwin_holes(&w) == holes);
    }
    /* §2.4 */
    volatile uint32_t f = 0; ev_post(&f, 1u << 5); ev_post_isr(&f, 1u << 2);
    uint32_t p = ev_take_all(&f); assert(f == 0u && p == 0x24u);
    assert(ev_next(&p) == 2 && ev_next(&p) == 5 && ev_next(&p) == -1);
    /* §2.5 */
    const uint8_t watt[3] = { 5, 3, 2 }, value[3] = { 8, 6, 3 };
    assert(best_loads(watt, value, 3, 7) == 0x5u && best_loads(watt, value, 3, 10) == 0x7u && best_loads(watt, value, 3, 1) == 0u);
    printf("ch02 tests: all passed\n");
    return 0;
}
