/* Lab 8.2 (§8.3) — 16 node IDs of one production batch, BATCH + stride * i, into 32 slots.
 * For each hash function: the slots used and the largest load, for the strides 1, 16 and 64; then its cycles.
 * Then your hash of a 64-bit radio address.
 */
#include <AecBench.h>
#include "hashcrc.h"
#include "contrast.h"
#include "your_turn.h"

#define BATCH 0x2F31A000u

static uint32_t h_any(int k, uint32_t id)
{
    switch (k) {
    case 0: return hash_mask(id, 5);
    case 1: return hash_mul32(id, 5);
    case 2: return hash_mod(id, 31);
    default: return hash_mix32(id, 5);
    }
}

static void load_line(int k, uint32_t stride, uint32_t hi_step)
{
    uint8_t load[32] = { 0 }, used = 0, mx = 0;
    for (uint32_t i = 0; i < 16; i++) {
        uint32_t s = (k < 4) ? h_any(k, BATCH + stride * i) : hash_id64_mine(BATCH + stride * i, 0x5A3C0000u + hi_step * i, 5);
        if (load[s]++ == 0u) used++;
        if (load[s] > mx) mx = load[s];
    }
    bench_print("    stride "); bench_print_u32(stride); bench_print(": slots used "); bench_print_u32(used);
    bench_print(", largest load "); bench_print_u32(mx); bench_println("");
}

void lab_8_2(void)
{
    static const char *const names[4] = { "key & 0x1F (the low bits)", "one multiplication", "key % 31 (a division)", "hash_mix32" };
    bench_println("Lab 8.2: 16 node IDs 0x2F31A000 + stride * i into 32 slots");
    for (int k = 0; k < 4; k++) {
        bench_println(names[k]);
        load_line(k, 1, 0); load_line(k, 16, 0); load_line(k, 64, 0);
    }
    volatile uint32_t id = BATCH + 0x40u;
    BENCH("cycles: key & 31          ", g_sink = hash_mask(id, 5));
    BENCH("cycles: one multiplication", g_sink = hash_mul32(id, 5));
    BENCH("cycles: key % 31          ", g_sink = hash_mod(id, 31));
    BENCH("cycles: hash_mix32        ", g_sink = hash_mix32(id, 5));
    bench_println("Your turn: hash_id64_mine, the low word in steps of 16 and the high word too");
    load_line(4, 16, 0); load_line(4, 0, 1); load_line(4, 16, 16);
    BENCH("cycles: hash_id64_mine    ", g_sink = hash_id64_mine(id, 0x5A3C0000u, 5));
}
