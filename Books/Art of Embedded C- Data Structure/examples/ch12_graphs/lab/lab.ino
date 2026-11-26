/* Chapter 12 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_12_1.c ... src/lab_12_3.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 12.1  (12.2) the mesh in bits, in bytes, in rows",
    "Lab 12.2  (12.3) groups that join",
    "Lab 12.3  (12.4) three ways to reach every node",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 12 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 3)) {
    case 1: lab_12_1(); break;
    case 2: lab_12_2(); break;
    case 3: lab_12_3(); break;
    }
}
