/* Chapter 5 — host-test of the rings.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_rings.c rings.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "rings.h"

static uint32_t rs = 12345u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    /* §5.1.3 the wrap-safe "earlier than" */
    assert(time_before(0xFFFFFFF0u, 5u) && !time_before(5u, 0xFFFFFFF0u) && !time_before(7u, 7u));

    /* §5.2 the byte ring: full, empty, FIFO order over 100 000 random operations across the 2^32 wrap */
    static ring_t r; uint8_t b;
    r.wr = r.rd = 0xFFFFFFF0u;
    for (uint32_t i = 0; i < RB_N; i++) assert(rb_put(&r, (uint8_t)i));
    assert(!rb_put(&r, 99u) && rb_count(&r) == RB_N);
    for (uint32_t i = 0; i < RB_N; i++) { assert(rb_get(&r, &b) && b == (uint8_t)i); }
    assert(!rb_get(&r, &b) && rb_count(&r) == 0u && r.wr == 0x30u);
    uint8_t next_in = 0, next_out = 0; uint32_t model = 0;
    for (int i = 0; i < 100000; i++) {
        if (rnd() & 1u) { bool ok = rb_put(&r, next_in); assert(ok == (model < RB_N)); if (ok) { next_in++; model++; } }
        else { bool ok = rb_get(&r, &b); assert(ok == (model > 0u)); if (ok) { assert(b == next_out); next_out++; model--; } }
        assert(rb_count(&r) == model);
    }

    /* §5.3 the event log: both policies, and the newest k */
    static evlog_t l; ev_t e, out[EV_N];
    ev_init(&l, EV_DROP_NEW);
    for (uint16_t i = 0; i < 20u; i++) { ev_t x = { 1000u + i, 1u, 0u, i }; (void)ev_put(&l, &x); }
    assert(ev_count(&l) == EV_N && l.lost == 4u);
    assert(ev_get(&l, &e) && e.arg == 0u);                          /* DROP_NEW keeps the oldest 16 */
    ev_init(&l, EV_OVERWRITE);
    for (uint16_t i = 0; i < 20u; i++) { ev_t x = { 1000u + i, 1u, 0u, i }; assert(ev_put(&l, &x)); }
    assert(ev_count(&l) == EV_N && l.lost == 4u);
    assert(ev_newest(&l, 3u, out) == 3u && out[0].arg == 17u && out[2].arg == 19u);
    assert(ev_newest(&l, 99u, out) == EV_N && out[0].arg == 4u && out[15].arg == 19u);
    assert(ev_get(&l, &e) && e.arg == 4u);                          /* OVERWRITE keeps the newest 16 */
    while (ev_get(&l, &e)) { }
    assert(ev_newest(&l, 4u, out) == 0u);
    l.wr = l.rd = 0xFFFFFFFAu;                                      /* across the wrap */
    for (uint16_t i = 0; i < 40u; i++) { ev_t x = { i, 2u, 0u, i }; (void)ev_put(&l, &x); }
    for (uint16_t i = 24u; i < 40u; i++) { assert(ev_get(&l, &e) && e.arg == i); }

    /* §5.4 the C11 ring and the blocks */
    static spsc_t q; sq_init(&q);
    uint8_t src[100], dst[100];
    for (int i = 0; i < 100; i++) src[i] = (uint8_t)(i * 7);
    assert(sq_put_block(&q, src, 100u) == SQ_N && !sq_put(&q, 1u));
    assert(sq_get_block(&q, dst, 10u) == 10u && memcmp(dst, src, 10) == 0);
    assert(sq_put_block(&q, src + 64, 36u) == 10u);
    assert(sq_get_block(&q, dst, 100u) == SQ_N && memcmp(dst, src + 10, 54) == 0 && memcmp(dst + 54, src + 64, 10) == 0);
    assert(!sq_get(&q, &b) && sq_put(&q, 5u) && sq_get(&q, &b) && b == 5u);

    /* §5.5 ping-pong: in time, then one late release */
    static uint8_t buf[2 * 8]; pingpong_t p; const uint8_t *d; uint8_t h;
    pp_init(&p, buf, 8u);
    assert(!pp_take(&p, &d, &h));
    pp_dma_half_done(&p, 0u); assert(pp_take(&p, &d, &h) && h == 0u && d == buf); pp_release(&p, 0u);
    pp_dma_half_done(&p, 1u); assert(pp_take(&p, &d, &h) && h == 1u && d == buf + 8);
    pp_dma_half_done(&p, 0u); assert(p.overruns == 1u);           /* A full: the DMA now writes B, still taken */
    pp_release(&p, 1u);                                             /* too late: B was a mix */
    assert(pp_take(&p, &d, &h) && h == 0u); pp_release(&p, 0u);
    pp_dma_half_done(&p, 1u); assert(p.overruns == 1u);           /* back in time: no new overrun */
    printf("ch05 tests: all passed\n");
    return 0;
}
