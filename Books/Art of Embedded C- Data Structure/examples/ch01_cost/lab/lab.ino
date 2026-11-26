/* Chapter 1 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_1_1.c ... src/lab_1_3.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 1.1  (1.2) how a search grows",
    "Lab 1.2  (1.3) a heap that fragments, a pool that does not",
    "Lab 1.3  (1.4, 1.5) layout, and tables in flash",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 1 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 3)) {
    case 1: lab_1_1(); break;
    case 2: lab_1_2(); break;
    case 3: lab_1_3(); break;
    }
}
