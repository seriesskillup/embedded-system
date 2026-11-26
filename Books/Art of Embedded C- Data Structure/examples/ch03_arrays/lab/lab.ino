/* Chapter 3 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_3_1.c ... src/lab_3_3.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 3.1  (3.2) write index vs erase-by-shift (about 1 s)",
    "Lab 3.2  (3.3) query time and range length",
    "the Lab Manual  (3.4) table vs float (about 3 s)",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 3 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 3)) {
    case 1: lab_3_1(); break;
    case 2: lab_3_2(); break;
    case 3: lab_3_3(); break;
    }
}
