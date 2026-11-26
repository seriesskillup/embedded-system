/* Chapter 11 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_11_1.c, src/lab_11_2.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 11.1  (11.2) a live percentile: Fenwick tree and histogram",
    "Lab 11.2  (11.3) the driest reading of the last hour: segment tree and rescan",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 11 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 2)) {
    case 1: lab_11_1(); break;
    case 2: lab_11_2(); break;
    }
}
