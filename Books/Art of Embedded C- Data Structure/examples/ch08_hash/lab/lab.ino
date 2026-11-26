/* Chapter 8 labs — the menu.
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Needs the AecBench library (examples/libraries/AecBench; book, Appendix A, §A.4).
 *
 * Each lab is in its own file:   src/lab_8_1.c ... src/lab_8_4.c
 * Your turn (the lab tasks):     src/your_turn.c   (the only file you change)
 * Open the Serial Monitor at 115200 baud, type the number of a lab, press Enter.
 */
#include <AecBench.h>
#include "src/labs.h"

static const char *const titles[] = {
    "Lab 8.1  (8.2) three ways to find the handler of a packet type",
    "Lab 8.2  (8.3) four hash functions on the node IDs of one batch",
    "Lab 8.3  (8.4) the node table: probes, a full table, tombstones",
    "Lab 8.4  (8.5) the birthday effect: random short addresses",
};

void setup(void)
{
    bench_begin("Art of Embedded C: Data Structures for Firmware, Chapter 8 labs");
}

void loop(void)
{
    switch (bench_menu(titles, 4)) {
    case 1: lab_8_1(); break;
    case 2: lab_8_2(); break;
    case 3: lab_8_3(); break;
    case 4: lab_8_4(); break;
    }
}
