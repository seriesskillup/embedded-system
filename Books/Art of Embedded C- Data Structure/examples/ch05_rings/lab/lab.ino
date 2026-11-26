/* Chapter 5 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_5_1.c ... src/lab_5_4.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 5.1  (5.2) a ring fed by a real interrupt",
    "Lab 5.2  (5.3) the event log: drop or overwrite",
    "Lab 5.3  (5.4) the price of order",
    "Lab 5.4  (5.5) ping-pong: find the processing limit",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 5 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 4)) {
    case 1: lab_5_1(); break;
    case 2: lab_5_2(); break;
    case 3: lab_5_3(); break;
    case 4: lab_5_4(); break;
    }
}
