/* Chapter 3 — host-test. Every function against a simple reference.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_arrays.c arrays.c ntc_table.c ntc_datasheet.c -o t -lm && ./t
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arrays.h"
#include "ntc_datasheet.h"


int main(void)
{
    srand(3);
    /* keep_in_range vs a copy-based reference */
    for (int trial = 0; trial < 20000; trial++) {
        int16_t a[64], ref[64]; size_t n = (size_t)(rand() % 64), m = 0;
        for (size_t i = 0; i < n; i++) a[i] = (int16_t)(rand() % 2001 - 1000);
        for (size_t i = 0; i < n; i++) if (a[i] >= -100 && a[i] <= 500) ref[m++] = a[i];
        size_t k = keep_in_range(a, n, -100, 500);
        assert(k == m && memcmp(a, ref, k * sizeof a[0]) == 0);
    }
    /* prefix sums vs direct sums */
    uint16_t x[200]; uint32_t pre[201];
    for (int i = 0; i < 200; i++) x[i] = (uint16_t)rand();
    prefix_build(x, 200, pre);
    for (size_t l = 0; l <= 200; l += 7) for (size_t r = l; r <= 200; r += 5) {
        uint32_t s = 0; for (size_t i = l; i < r; i++) s += x[i];
        assert(range_sum(pre, l, r) == s);
    }
    /* u32_to_dec vs snprintf, and the capacity check */
    for (int i = 0; i < 100000; i++) {
        uint32_t v = (i < 1000) ? (uint32_t)i : ((uint32_t)rand() << 16) ^ (uint32_t)rand();
        char a1[11], a2[16];
        size_t n = u32_to_dec(a1, sizeof a1, v);
        snprintf(a2, sizeof a2, "%lu", (unsigned long)v);
        assert(n == strlen(a2) && strcmp(a1, a2) == 0);
    }
    { char small[3]; assert(u32_to_dec(small, sizeof small, 123u) == 0u); assert(u32_to_dec(small, sizeof small, 12u) == 2u); }
    /* searches agree, including empty arrays and duplicates */
    for (int trial = 0; trial < 20000; trial++) {
        uint16_t a[100]; size_t n = (size_t)(rand() % 100);
        uint16_t v = 0;
        for (size_t i = 0; i < n; i++) { v = (uint16_t)(v + rand() % 3); a[i] = v; }
        uint16_t key = (uint16_t)(rand() % (v + 3));
        size_t p = linear_first_ge(a, n, key, NULL);
        assert(lower_bound_u16(a, n, key, NULL) == p);
        assert(p == n || a[p] >= key);
        assert(p == 0 || a[p - 1] < key);
    }
    /* NTC table: error against the data sheet (its R-T table), inside the table range */
    double worst = 0.0; uint16_t worst_v = 0;
    for (uint16_t v = ntc_adc[0]; v <= ntc_adc[NTC_N - 1]; v++) {
        ntc_status st; int16_t t = ntc_to_dC(v, &st);
        assert(st == NTC_OK || v == ntc_adc[0] || v == ntc_adc[NTC_N - 1]);
        double e = fabs(t - ds_dC_of_adc(v));
        if (e > worst) { worst = e; worst_v = v; }
    }
    ntc_status st;
    (void)ntc_to_dC(100, &st);  assert(st == NTC_BELOW);
    (void)ntc_to_dC(4000, &st); assert(st == NTC_ABOVE);
    printf("NTC table (%d points): worst error %.2f degC at ADC value %u\n", NTC_N, worst / 10.0, worst_v);
    fflush(stdout);
    assert(worst / 10.0 < 1.0);          /* below the tolerance of the NTC part (about 1 degC) */
    puts("ch03 tests: all passed");
    return 0;
}
