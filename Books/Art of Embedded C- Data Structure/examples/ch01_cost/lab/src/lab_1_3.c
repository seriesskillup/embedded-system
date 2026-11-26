/* Lab 1.3 (§1.4, §1.5) — layout, and tables in flash.
 * Part a: the size and the field offsets of the node record in two orders, and the cycles of reading its id
 * aligned and packed (misaligned). Part b: the cycles of summing the 21
 * entries of the calibration table from flash (const) and from RAM (not const). Part c: the start and end of the
 * memory regions of this sketch, from the linker's symbols. Your turn: the size of a struct from its field sizes.
 */
#include <AecBench.h>
#include <stddef.h>
#include "costs.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

extern uint32_t __data_start__, __data_end__, __bss_start__, __bss_end__, __StackTop, __etext;   /* the Arduino SAMD linker script */

void lab_1_3(void)
{
    bench_println("Lab 1.3a: the node record");
    bench_print("  mixed order: sizeof "); bench_print_u32(sizeof(rec_mixed_t));
    bench_print(", id at "); bench_print_u32(offsetof(rec_mixed_t, id)); bench_print(", last_ms at "); bench_print_u32(offsetof(rec_mixed_t, last_ms));
    bench_print(", last_seq at "); bench_print_u32(offsetof(rec_mixed_t, last_seq)); bench_println("");
    bench_print("  sorted by size: sizeof "); bench_print_u32(sizeof(rec_sorted_t));
    bench_print(", last_seq at "); bench_print_u32(offsetof(rec_sorted_t, last_seq)); bench_print(", used at "); bench_print_u32(offsetof(rec_sorted_t, used));
    bench_println("");
    static rec_sorted_t rs; static rec_packed_t rp;
    BENCH("  read id: sorted (aligned)    ", { g_sink = rec_sorted_id(&rs); });
    BENCH("  read id: packed (misaligned) ", { g_sink = rec_packed_id(&rp); });

    bench_println("Lab 1.3b: the sum of 21 table entries");
    BENCH("  const table (flash)          ", { g_sink = table_sum(ntc_adc_flash, NTC_POINTS); });
    BENCH("  table in RAM                 ", { g_sink = table_sum(ntc_adc_ram, NTC_POINTS); });
    bench_print("  addresses: flash table "); bench_print_hex((uint32_t)(uintptr_t)ntc_adc_flash);
    bench_print(", RAM table "); bench_print_hex((uint32_t)(uintptr_t)ntc_adc_ram); bench_println("");

    bench_println("Lab 1.3c: the memory regions of this sketch");
    bench_print("  end of code and constants  "); bench_print_hex((uint32_t)(uintptr_t)&__etext); bench_println("");
    bench_print("  .data (initialized)        "); bench_print_hex((uint32_t)(uintptr_t)&__data_start__); bench_print(" .. "); bench_print_hex((uint32_t)(uintptr_t)&__data_end__); bench_println("");
    bench_print("  .bss  (zeroed)             "); bench_print_hex((uint32_t)(uintptr_t)&__bss_start__); bench_print(" .. "); bench_print_hex((uint32_t)(uintptr_t)&__bss_end__); bench_println("");
    bench_print("  top of the stack           "); bench_print_hex((uint32_t)(uintptr_t)&__StackTop); bench_println("");
    uint32_t here; bench_print("  a local variable now       "); bench_print_hex((uint32_t)(uintptr_t)&here); bench_println("");

    bench_println("Your turn: the size of a struct from its fields");
    static const uint8_t mixed[] = { 1, 4, 1, 4, 2 }, sorted[] = { 4, 4, 2, 1, 1 }, small[] = { 1, 2, 1 };
    int ok = struct_size_mine(mixed, 5) == sizeof(rec_mixed_t) && struct_size_mine(sorted, 5) == sizeof(rec_sorted_t)
          && struct_size_mine(small, 3) == 6u;
    bench_println(ok ? "  20, 12 and 6: correct" : "  WRONG (want 20 for the mixed order, 12 sorted, 6 for {1, 2, 1})");
}
