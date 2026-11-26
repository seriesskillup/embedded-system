/* The bench check (XIAO SAMD21). Upload it once after the setup of the book, Appendix A, and the Lab Manual, Setting Up the Bench.
 * It checks that the board, the IDE and the bench kit AecBench work together, and prints a few first costs:
 * the overhead of a measurement, one addition, a division against a shift, a read from flash and from RAM.
 * Open the Serial Monitor at 115200 baud. Probe A (D9) pulses during every measured section.
 */
#include <AecBench.h>

static const uint16_t table_flash[64] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
    17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
    41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64 };
static uint16_t table_ram[64];
static volatile uint32_t a = 1000003u, b = 7u;

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware: bench check");
    for (int i = 0; i < 64; i++) table_ram[i] = table_flash[i];
    bench_println("The measuring: min and max of 100 runs, the overhead already subtracted");
    BENCH("  an empty section           ", { });
    BENCH("  one addition (volatile)    ", { g_sink = a + b; });
    BENCH("  a / b (library call)       ", { g_sink = a / b; });
    BENCH("  a >> 3 (a shift)           ", { g_sink = a >> 3; });
    BENCH("  a % 8 as a & 7             ", { g_sink = a & 7u; });
    uint32_t s;
    BENCH("  sum of 64 entries, flash   ", { s = 0; for (int i = 0; i < 64; i++) s += table_flash[i]; g_sink = s; });
    BENCH("  sum of 64 entries, RAM     ", { s = 0; for (int i = 0; i < 64; i++) s += table_ram[i]; g_sink = s; });
    bench_print("millis() now: "); bench_print_u32(millis()); bench_println(" ms");
    bench_println(g_sink == 2080u ? "bench check: OK" : "bench check: the sums differ: check the board package");
}

void loop(void)
{
    probe_high(PROBE_B); delay(1); probe_low(PROBE_B); delay(9);   /* D10: a 1 ms pulse every 10 ms, for the logic analyzer */
}
