/* Chapter 2 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_2_1.c ... src/lab_2_4.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 2.1  (2.2) count and find: popcount, the lowest bit",
    "Lab 2.2  (2.3) the duplicate window",
    "Lab 2.3  (2.4) a lost event, caught",
    "Lab 2.4  (2.5) every subset: how fast 2^n grows",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 2 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 4)) {
    case 1: lab_2_1(); break;
    case 2: lab_2_2(); break;
    case 3: lab_2_3(); break;
    case 4: lab_2_4(); break;
    }
}
