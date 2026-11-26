/* Lab 3.3 (§3.4) — ADC value to temperature: small table, float formula, and yours.
 * 100 ADC values spread over the table range; min and max cycles over all of them.
 * Then the worst difference from the float formula (the Beta equation) over the table range.
 * The table follows the data sheet; the Beta equation is up to 3 degC off at -20 degC, so a large
 * difference there is the float formula, not the table.
 *
 * The flash column: set NTC_FLOAT to 0 (no float code) and to 1, and build each time.
 */
#include <AecBench.h>
#include "arrays.h"
#include "ntc_float.h"
#include "your_turn.h"

#define NTC_FLOAT 1              /* 1: include the float formula; 0: leave it out */

static volatile uint16_t v_code;

static void row(const char *label, int which)
{
    uint32_t lo = UINT32_MAX, hi = 0u, mn, mx;
    ntc_status st;
    for (uint32_t k = 0; k < 100u; k++) {
        v_code = (uint16_t)(421u + 32u * k);                  /* 421 .. 3589 */
        if (which == 0)      AEC_MEASURE(mn, mx, g_sink = (uint32_t)ntc_to_dC(v_code, &st));
#if NTC_FLOAT
        else if (which == 1) AEC_MEASURE(mn, mx, g_sink = (uint32_t)ntc_float_dC(v_code));
#endif
        else                 AEC_MEASURE(mn, mx, g_sink = (uint32_t)ntc_mine(v_code));
        if (mn < lo) lo = mn;
        if (mx > hi) hi = mx;
    }
    bench_print_row(label, lo, hi);
}

#if NTC_FLOAT
static void worst(const char *label, int which)             /* in 0.1 degC, against the float Beta formula */
{
    int32_t w = 0;
    ntc_status st;
    for (uint16_t c = (uint16_t)(ntc_adc[0] + 1u); c < ntc_adc[NTC_N - 1]; c++) {
        int32_t t = (which == 0) ? ntc_to_dC(c, &st) : ntc_mine(c);
        int32_t e = t - ntc_float_dC(c);
        if (e < 0) e = -e;
        if (e > w) w = e;
    }
    bench_print("  ");  bench_print(label);  bench_print("  worst difference ");
    bench_print_i32(w);  bench_println(" (0.1 degC)");
}
#endif

void lab_3_3(void)
{
    bench_println("Lab 3.3: ADC value to temperature (cycles, over 100 ADC values)");
    row("  table + interpolation  ntc_to_dC", 0);
#if NTC_FLOAT
    row("  float with logf        ntc_float_dC", 1);
#endif
    row("  yours                  ntc_mine", 2);
#if NTC_FLOAT
    worst("table + interpolation", 0);
    worst("yours                ", 2);
#endif
}
