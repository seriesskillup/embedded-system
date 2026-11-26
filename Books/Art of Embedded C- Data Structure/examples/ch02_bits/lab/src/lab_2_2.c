/* Lab 2.2 (§2.3) — the duplicate window of one node.
 * The usual case (the next number), a repeat, the worst case (a jump of 63: a range across both words), and a
 * list of the last 64 numbers searched one by one. Your turn: the missing numbers of the window.
 */
#include <AecBench.h>
#include "bits.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

void lab_2_2(void)
{
    static seqwin_t w; static seqlist_t l; uint32_t lost = 0, cmp = 0; bool rs;
    seqwin_init(&w); (void)seqwin_check(&w, 1000u, &lost, &rs);
    static uint16_t s; s = 1000u;
    bench_println("Lab 2.2: one packet through the window (cycles)");
    BENCH("  the next number (ahead 1)  ", { s++; (void)seqwin_check(&w, s, &lost, &rs); });
    BENCH("  a repeat (dup)             ", { (void)seqwin_check(&w, s, &lost, &rs); });
    BENCH("  a jump of 63               ", { s = (uint16_t)(s + 63u); (void)seqwin_check(&w, s, &lost, &rs); });
    l.n = 0; l.next = 0;
    for (uint16_t i = 0; i < 64; i++) (void)seqlist_accept(&l, i, &cmp);
    s = 64u;
    BENCH("  list of 64: a new number   ", { (void)seqlist_accept(&l, s++, &cmp); });
    BENCH("  list of 64: a repeat       ", { (void)seqlist_accept(&l, (uint16_t)(s - 1u), &cmp); });

    bench_println("Your turn: holes_list_mine");
    seqwin_init(&w); lost = 0;
    (void)seqwin_check(&w, 65530u, &lost, &rs);
    for (uint16_t q = 65531u; q != 10u; q++) if (q != 65534u && q != 2u && q != 3u) (void)seqwin_check(&w, q, &lost, &rs);
    static uint16_t out[64]; size_t n = holes_list_mine(&w, out);
    bench_print("  holes: "); for (size_t i = 0; i < n; i++) { bench_print_u32(out[i]); bench_print(" "); }
    bench_println(n == 3 && out[0] == 65534u && out[1] == 2u && out[2] == 3u ? "  correct" : "  WRONG (want 65534 2 3)");
}
