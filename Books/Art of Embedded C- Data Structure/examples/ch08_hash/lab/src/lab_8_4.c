/* Lab 8.4 (§8.5) — n nodes each pick a random 16-bit short address. In how many of 1 000 networks do two
 * nodes pick the same address? A bitmap of 65 536 bits (8 KB of SRAM) remembers the addresses already taken.
 * The formula of §8.5 is printed next to it (x 1000). Then your simulation: draws until the first repeat.
 */
#include <AecBench.h>
#include <string.h>
#include "your_turn.h"

static uint32_t taken[65536u / 32u];                      /* 8 KB: one bit per address */

void lab_8_4(void)
{
    static const uint16_t ns[5] = { 50, 100, 200, 300, 500 };
    static const uint16_t formula_x1000[5] = { 19, 73, 262, 496, 852 };   /* §8.5, Table 8.16 */
    uint32_t seed = 1u;
    bench_println("Lab 8.4: random 16-bit addresses; networks (of 1000) with a repeat");
    for (int k = 0; k < 5; k++) {
        uint32_t with_repeat = 0;
        for (int net = 0; net < 1000; net++) {
            memset(taken, 0, sizeof taken);
            for (uint16_t i = 0; i < ns[k]; i++) {
                uint16_t a = (uint16_t)xorshift32(&seed);
                uint32_t bit = 1u << (a & 0x1Fu);
                if (taken[a >> 5] & bit) { with_repeat++; break; }
                taken[a >> 5] |= bit;
            }
        }
        bench_print("  n = "); bench_print_u32(ns[k]); bench_print(": simulated "); bench_print_u32(with_repeat);
        bench_print(", formula "); bench_print_u32(formula_x1000[k]); bench_println("");
    }
    bench_println("Your turn: average draws until the first repeat (1000 runs)");
    for (unsigned bits = 8; bits <= 16; bits += 8) {
        uint32_t sum = 0;
        for (int r = 0; r < 1000; r++) sum += draws_to_repeat_mine(&seed, bits);
        bench_print("  "); bench_print_u32(bits); bench_print(" bits: "); bench_print_u32(sum / 1000u); bench_println("");
    }
}
