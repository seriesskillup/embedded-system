/* Chapter 3 project — run the box thermometer on the PC, without the board.
 * Two hours of a simulated room: 21 C that slowly warms by 2 C, a little noise, and a hand
 * on the sensor for 2 minutes at 1:30. The ADC values come from the NTC data sheet
 * (its R-T table, ntc_datasheet.c), so the whole chain runs: v -> table -> history -> report.
 *
 *   gcc -std=c17 -Wall -Ithermo/src sim.c thermo/src/history.c thermo/src/stats.c \
 *       thermo/src/report.c thermo/src/arrays.c thermo/src/ntc_table.c ../ntc_datasheet.c -I.. -lm -o sim && ./sim
 */
#include <math.h>
#include <stdio.h>
#include "history.h"
#include "report.h"
#include "arrays.h"
#include "ntc_datasheet.h"

static history_t h;


static void print_line(const char *line) { printf("%s\n", line); }

int main(void)
{
    uint32_t oor = 0, rnd = 7u;
    history_init(&h, 0u);
    for (uint32_t sec = 1; sec <= 7200u; sec++) {
        double t = 21.0 + 2.0 * sec / 7200.0;                           /* slow warming */
        if (sec >= 5400u && sec < 5520u) t = 31.0;                      /* a hand on the sensor */
        rnd = rnd * 1664525u + 1013904223u;
        int v = (int)lround(ds_adc_of_temp(t)) + (int)(rnd >> 30) - 1;                    /* noise: -1 .. +2 steps */
        ntc_status st;
        int16_t dC = ntc_to_dC((uint16_t)v, &st);
        if (st != NTC_OK) oor++;
        history_add(&h, dC);
        if (sec == 600u || sec == 5460u || sec == 7200u) {
            printf("--- button pressed ---\n");
            report_print(&h, oor, print_line);
        }
    }
    return 0;
}
