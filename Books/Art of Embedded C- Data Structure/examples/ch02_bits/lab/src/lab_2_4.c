/* Lab 2.4 (§2.5) — every subset: the time of best_loads for 4, 8, 12 and 16 loads, and your Gray-code version. */
#include <AecBench.h>
#include "bits.h"
#include "your_turn.h"
#include "labs.h"

void lab_2_4(void)
{
    static const uint8_t watt[16]  = { 5, 3, 2, 4, 6, 1, 7, 2, 3, 5, 4, 2, 6, 3, 1, 2 };
    static const uint8_t value[16] = { 8, 6, 3, 5, 9, 2, 9, 4, 5, 7, 6, 3, 8, 4, 2, 3 };
    bench_println("Lab 2.4: the best loads within 20 W: every subset (us)   counting / yours (Gray code)");
    int ok = 1;
    for (unsigned n = 4; n <= 16; n += 4) {
        uint32_t t0 = micros(); uint32_t a = best_loads(watt, value, n, 20u); uint32_t t1 = micros();
        uint32_t b = best_loads_gray_mine(watt, value, n, 20u); uint32_t t2 = micros();
        uint32_t va = 0, vb = 0;
        for (unsigned k = 0; k < n; k++) { if (a & (1u << k)) va += value[k]; if (b & (1u << k)) vb += value[k]; }
        if (va != vb) ok = 0;
        bench_print("  "); bench_print_u32(n); bench_print(" loads, "); bench_print_u32(1u << n); bench_print(" subsets: ");
        bench_print_u32(t1 - t0); bench_print(" / "); bench_print_u32(t2 - t1); bench_print(" us, best value ");
        bench_print_u32(va); bench_println("");
    }
    bench_println(ok ? "  your Gray-code search: the same best value, correct" : "  your Gray-code search: WRONG");
}
