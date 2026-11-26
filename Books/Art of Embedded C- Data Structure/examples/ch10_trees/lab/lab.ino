/* Chapter 10 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_10_1.c ... src/lab_10_3.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 10.1  (10.2) the height of real trees",
    "Lab 10.2  (10.3) the stack of two walks",
    "Lab 10.3  (10.4) a console with short forms",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 10 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 3)) {
    case 1: lab_10_1(); break;
    case 2: lab_10_2(); break;
    case 3: lab_10_3(); break;
    }
}
