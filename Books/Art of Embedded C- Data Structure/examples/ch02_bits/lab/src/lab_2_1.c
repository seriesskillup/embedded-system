/* Lab 2.1 (§2.2) — count and find.
 * Part a: popcount, three ways, on an empty word, a sparse word (3 bits) and a full word: cycles.
 * Part b: the position of the lowest bit: a loop over the bits against the de Bruijn multiply (no CLZ on the M0+).
 * Your turn: a table of 16 entries, one nibble at a time.
 */
#include <AecBench.h>
#include "bits.h"
#include "your_turn.h"
#include "labs.h"

static unsigned index_loop(uint32_t one_bit) { unsigned k = 0; while (!(one_bit & 1u)) { one_bit >>= 1; k++; } return k; }

void lab_2_1(void)
{
    static volatile uint32_t in[3] = { 0x00000000u, 0x00010048u, 0xFFFFFFFFu };
    static const char *const name[3] = { "  0x00000000 ", "  0x00010048 ", "  0xFFFFFFFF " };
    bench_println("Lab 2.1a: popcount (cycles)          Kernighan / SWAR / yours");
    int ok = 1;
    for (int i = 0; i < 3; i++) {
        bench_print(name[i]); bench_println("");
        BENCH("    Kernighan   ", { g_sink = (uint32_t)popcount_kern(in[i]); });
        BENCH("    SWAR        ", { g_sink = (uint32_t)popcount_swar(in[i]); });
        BENCH("    yours       ", { g_sink = (uint32_t)popcount_nibble_mine(in[i]); });
        if (popcount_nibble_mine(in[i]) != popcount_swar(in[i])) ok = 0;
    }
    for (uint32_t x = 1u, i = 0; i < 1000u; i++, x = x * 1664525u + 1013904223u) if (popcount_nibble_mine(x) != popcount_swar(x)) ok = 0;
    bench_println(ok ? "  your popcount: correct" : "  your popcount: WRONG");

    bench_println("Lab 2.1b: the position of a single 1 bit (cycles)");
    static volatile uint32_t b1 = 1u << 1, b30 = 1u << 30;
    BENCH("  loop, bit 1    ", { g_sink = index_loop(b1); });
    BENCH("  loop, bit 30   ", { g_sink = index_loop(b30); });
    BENCH("  de Bruijn, 1   ", { g_sink = bit_index(b1); });
    BENCH("  de Bruijn, 30  ", { g_sink = bit_index(b30); });
}
