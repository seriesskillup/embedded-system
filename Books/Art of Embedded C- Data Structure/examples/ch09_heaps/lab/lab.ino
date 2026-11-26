/* Chapter 9 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_9_1.c ... src/lab_9_3.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 9.1  (9.2) timers under load: sorted array and heap",
    "Lab 9.2  (9.3) cancel a timer: search or position table",
    "Lab 9.3  (9.4) one tick of a timer wheel",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 9 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 3)) {
    case 1: lab_9_1(); break;
    case 2: lab_9_2(); break;
    case 3: lab_9_3(); break;
    }
}
