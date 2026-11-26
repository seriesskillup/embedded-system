/* Chapter 6 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_6_1.c ... src/lab_6_3.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 6.1  (6.2) the undo stack: refuse or forget",
    "Lab 6.2  (6.3) the worst case and a typical case",
    "Lab 6.3  (6.4) a tree that is too deep",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 6 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 3)) {
    case 1: lab_6_1(); break;
    case 2: lab_6_2(); break;
    case 3: lab_6_3(); break;
    }
}
