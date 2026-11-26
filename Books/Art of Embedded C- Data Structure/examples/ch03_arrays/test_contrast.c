/* Chapter 3 — shows where each weak version fails. */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "contrast.h"
#include "ntc_datasheet.h"


int main(void)
{
    /* 1. in place vs shift: same result, very different work */
    enum { N = 512 };
    static int16_t a[N], b[N];
    uint32_t seed = 12345u, bad = 0;
    for (size_t i = 0; i < N; i++) {
        seed = seed * 1103515245u + 12345u;
        a[i] = (int16_t)((seed >> 16) % 1000u);
        if ((seed >> 8) % 10u == 0u) { a[i] = -1; bad++; }   /* about 10 % bad */
    }
    memcpy(b, a, sizeof a);
    uint32_t moves = 0;
    size_t k1 = keep_in_range(a, N, 0, 999);
    size_t k2 = keep_in_range_shift(b, N, 0, 999, &moves);
    assert(k1 == k2 && memcmp(a, b, k1 * sizeof a[0]) == 0);
    printf("filter n=%d, %u bad: write index <= %zu writes, shift = %u moves\n", N, bad, k1, moves);

    /* 2. prefix sums agree with the naive sum */
    static uint16_t x[1440]; static uint32_t pre[1441];
    for (size_t i = 0; i < 1440; i++) x[i] = (uint16_t)(i * 7u % 4096u);
    prefix_build(x, 1440, pre);
    for (size_t l = 0; l <= 1440; l += 37)
        for (size_t r = l; r <= 1440; r += 53) assert(range_sum(pre, l, r) == range_sum_naive(x, l, r));

    /* 3. off-by-one capacity: a sentinel byte after the buffer */
    char buf[6];                                /* cap = 5, sentinel at buf[5] */
    memset(buf, '#', sizeof buf);
    assert(u32_to_dec(buf, 5, 12345u) == 0u && buf[5] == '#');
    u32_to_dec_offby1(buf, 5, 12345u);
    printf("u32_to_dec_offby1(cap 5, 12345): sentinel after buffer = 0x%02x (was '#')\n", (unsigned char)buf[5]);
    assert(buf[5] == '\0');

    /* 4. lo = mid: stuck for a key larger than a[0] in a 2-element range */
    const uint16_t s[4] = {10, 20, 30, 40};
    bool stuck;
    lower_bound_stuck(s, 4, 15, 1000, &stuck);
    printf("lower_bound_stuck(key 15): %s\n", stuck ? "endless loop (stopped by the step limit)" : "ended");
    assert(stuck);

    /* 5. interpolation order: worst error over every ADC value in the table range */
    double w_ok = 0, w_div = 0, w_nr = 0; ntc_status st;
    for (uint16_t c = (uint16_t)(ntc_adc[0] + 1u); c < ntc_adc[NTC_N - 1]; c++) {
        double m = ds_dC_of_adc(c);
        double e1 = fabs(ntc_to_dC(c, &st) - m), e2 = fabs(ntc_divide_first(c) - m), e3 = fabs(ntc_no_round(c) - m);
        if (e1 > w_ok) w_ok = e1;
        if (e2 > w_div) w_div = e2;
        if (e3 > w_nr) w_nr = e3;
    }
    printf("NTC worst error: multiply first + round %.2f C, no rounding %.2f C, divide first %.2f C\n",
           w_ok / 10.0, w_nr / 10.0, w_div / 10.0);
    assert(w_div > 10.0 * w_ok);

    puts("ch03 contrast tests: all passed");
    return 0;
}
