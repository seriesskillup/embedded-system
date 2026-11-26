/* Chapter 3 labs — check your "Your turn" functions on the PC, no board needed.
 * It checks that each function gives the RIGHT RESULT. Only the board shows how FAST it is.
 *
 *   cd examples/ch03_arrays/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/arrays.c ../src/ntc_table.c ../src/ntc_datasheet.c -lm -o check && ./check
 *
 * In an online compiler (OnlineGDB and similar), add the files check_your_turn.c, your_turn.c,
 * your_turn.h, arrays.c, arrays.h, ntc_table.c, ntc_pow2_table.h, ntc_datasheet.c and ntc_datasheet.h to one project and run it.
 */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "your_turn.h"
#include "arrays.h"
#include "ntc_datasheet.h"

static int fails;

static void report(const char *lab, int ok, const char *hint)
{
    printf("%-44s %s\n", lab, ok ? "correct" : "WRONG");
    if (!ok) { printf("    hint: %s\n", hint); fails++; }
}

static uint32_t next(uint32_t *r) { *r = *r * 1664525u + 1013904223u; return *r ^ (*r >> 13); }


int main(void)
{
    uint32_t r = 12345u;
    int ok;

    ok = 1;                                                   /* Lab 3.1 */
    for (int t = 0; t < 20000 && ok; t++) {
        int16_t a[40], ref[40];
        size_t n = next(&r) % 40u, m = 0;
        for (size_t i = 0; i < n; i++) a[i] = (int16_t)(next(&r) % 4u);          /* many repeats */
        for (size_t i = 0; i < n; i++) if (m == 0 || a[i] != ref[m - 1]) ref[m++] = a[i];
        size_t k = drop_repeats_mine(a, n);
        ok = (k == m) && memcmp(a, ref, m * sizeof a[0]) == 0;
    }
    report("Lab 3.1 drop_repeats_mine", ok, "keep a[i] when it differs from the last KEPT value, a[k - 1]; a[0] is always kept");

    ok = 1;                                                   /* Lab 3.2 */
    {
        static uint16_t x[1440], pre16[1441];
        for (size_t i = 0; i < 1440; i++) x[i] = (uint16_t)(next(&r) & 0x0FFFu);   /* 12-bit samples */
        prefix16_build_mine(x, 1440, pre16);
        for (size_t l = 0; l < 1440 && ok; l++)
            for (size_t len = 1; len <= 16 && l + len <= 1440 && ok; len++) {
                uint32_t s = 0;
                for (size_t i = l; i < l + len; i++) s += x[i];
                ok = range16_avg_mine(pre16, l, l + len) == (uint16_t)(s / len);
            }
    }
    report("Lab 3.2 prefix16_build_mine, range16_avg_mine", ok,
           "uint16_t values become int first (§3.3.1): make the difference wrap at 16 bits with a cast, then divide");

    ok = 1;                                                   /* the Lab Manual */
    {
        double worst = 0.0;
        for (uint16_t c = (uint16_t)(ntc_adc[0] + 1u); c < ntc_adc[NTC_N - 1]; c++) {
            double e = fabs(ntc_mine(c) - ds_dC_of_adc(c));
            if (e > worst) worst = e;
        }
        printf("    ntc_mine: worst error %.2f degC\n", worst / 10.0);
        ok = worst < 2.0;                                     /* 0.2 degC */
    }
    report("Lab 3.3 ntc_mine", ok, "i = v >> 6, f = v & 63; t = t[i] + ((t[i+1] - t[i]) * f + 32) >> 6");

    printf("%s\n", fails ? "Fix the WRONG ones, then measure on the board." : "All correct. Now measure them on the board.");
    return fails ? 1 : 0;
}
