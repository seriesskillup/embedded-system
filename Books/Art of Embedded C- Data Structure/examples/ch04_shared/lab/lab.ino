/* Chapter 4 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_4_1.c ... src/lab_4_4.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 4.1  (4.2) a count with two writers, and with one",
    "Lab 4.2  (4.3) a torn 64-bit read",
    "Lab 4.3  (4.4) a record copied while it changes",
    "Lab 4.4  (4.5) a flag the compiler reads once",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 4 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 4)) {
    case 1: lab_4_1(); break;
    case 2: lab_4_2(); break;
    case 3: lab_4_3(); break;
    case 4: lab_4_4(); break;
    }
}
