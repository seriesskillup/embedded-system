/* Lab 6.2 (§6.3) — the worst case and a typical case.
 * Two logs of 256 readings: a field that only dries (x[i] = 2000 - i), the worst case of the forward search,
 * and noisy readings from a fixed seed. The forward search, the monotonic stack, and your backward jump.
 */
#include <AecBench.h>
#include "stacks.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

#define N 256u
static uint16_t x[N], w1[N], w2[N], w3[N], scr[N];

static void run(const char *name)
{
    uint32_t cmp = 0;
    bench_print(name);  bench_println("");
    uint32_t t0 = micros();  next_wetter_naive(x, N, w1, &cmp);  uint32_t t_naive = micros() - t0;
    t0 = micros();  next_wetter(x, N, w2, scr);  uint32_t t_stack = micros() - t0;
    t0 = micros();  next_wetter_back_mine(x, N, w3);  uint32_t t_mine = micros() - t0;
    int same = 1, mine = 1;
    for (uint32_t i = 0; i < N; i++) { if (w1[i] != w2[i]) same = 0; if (w3[i] != w2[i]) mine = 0; }
    bench_print("  forward search  ");  bench_print_u32(t_naive);  bench_print(" us, ");  bench_print_u32(cmp);  bench_println(" comparisons");
    bench_print("  monotonic stack ");  bench_print_u32(t_stack);  bench_println(same ? " us, same waits" : " us, DIFFERENT waits");
    bench_print("  yours (backward) ");  bench_print_u32(t_mine);  bench_println(mine ? " us, same waits" : " us, WRONG waits");
}

void lab_6_2(void)
{
    bench_println("Lab 6.2: the waits of 256 readings, three ways");
    for (uint32_t i = 0; i < N; i++) x[i] = (uint16_t)(2000u - i);
    run(" a field that only dries:");
    uint32_t r = 2024u;
    for (uint32_t i = 0; i < N; i++) { r = r * 1664525u + 1013904223u; x[i] = (uint16_t)(1400u + (r >> 16) % 64u); }
    run(" noisy readings:");
}
