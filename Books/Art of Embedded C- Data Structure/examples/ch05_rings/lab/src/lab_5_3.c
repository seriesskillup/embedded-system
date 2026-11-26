/* Lab 5.3 (§5.4) — the price of order.
 * The same put + get three ways: a compiler barrier (rb_*), C11 release and acquire (sq_*, the compiler adds DMB),
 * and 16 bytes as 16 puts against one block with one publish.
 * Your turn: rb_put_block_mine, one publish of wr for a whole block.
 */
#include <AecBench.h>
#include "rings.h"
#include "your_turn.h"
#include "labs.h"

void lab_5_3(void)
{
    static ring_t r;  static spsc_t q;  uint8_t b;
    static const uint8_t src[16] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    static uint8_t dst[16];
    rb_init(&r);  sq_init(&q);
    bench_println("Lab 5.3: one put + one get");
    BENCH("  compiler barrier (rb_)      ", { (void)rb_put(&r, 1u); (void)rb_get(&r, &b); });
    BENCH("  release / acquire (sq_)     ", { (void)sq_put(&q, 1u); (void)sq_get(&q, &b); });
    bench_println("16 bytes in, 16 bytes out");
    BENCH("  16 x sq_put, 16 x sq_get    ", { for (int k = 0; k < 16; k++) (void)sq_put(&q, src[k]); for (int k = 0; k < 16; k++) (void)sq_get(&q, &dst[k]); });
    BENCH("  sq_put_block, sq_get_block  ", { (void)sq_put_block(&q, src, 16u); (void)sq_get_block(&q, dst, 16u); });

    bench_println("Your turn: rb_put_block_mine");
    rb_init(&r);
    r.wr = r.rd = 0xFFFFFFF8u;                      /* across the wrap of the counters */
    int ok = (rb_put_block_mine(&r, src, 16u) == 16u) && r.wr == 8u;
    for (int k = 0; k < 16 && ok; k++) ok = rb_get(&r, &b) && b == src[k];
    for (int k = 0; k < 3 && ok; k++) ok = rb_put_block_mine(&r, src, 16u) == 16u;
    ok = ok && rb_put_block_mine(&r, src, 16u) == 16u && rb_put_block_mine(&r, src, 16u) == 0u && rb_count(&r) == RB_N;
    bench_println(ok ? "  16 bytes, one publish, the rest refused when full: correct" : "  WRONG (want: as many as fit, in order, wr moved once)");
    rb_init(&r);
    BENCH("  16 x rb_put                 ", { r.wr = r.rd = 0u; for (int k = 0; k < 16; k++) (void)rb_put(&r, src[k]); });
    BENCH("  rb_put_block_mine (16)      ", { r.wr = r.rd = 0u; g_sink = rb_put_block_mine(&r, src, 16u); });
}
