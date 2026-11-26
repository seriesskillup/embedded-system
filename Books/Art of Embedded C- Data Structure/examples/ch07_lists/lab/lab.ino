/* Chapter 7 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_7_1.c ... src/lab_7_3.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 7.1  (7.2) 32 timers: sorted array against a list",
    "Lab 7.2  (7.3) where is the link?",
    "Lab 7.3  (7.4) a pool against malloc",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 7 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 3)) {
    case 1: lab_7_1(); break;
    case 2: lab_7_2(); break;
    case 3: lab_7_3(); break;
    }
}
