/* Chapter 3 project — host tests.
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -Ithermo/src \
 *       test_thermo.c thermo/src/history.c thermo/src/stats.c thermo/src/report.c \
 *       thermo/src/arrays.c thermo/src/ntc_table.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "history.h"
#include "stats.h"
#include "report.h"
#include "arrays.h"

static history_t h;
static int16_t   all[20000];                 /* every sample, for the slow reference */

static int32_t ref_sum(uint32_t count, uint32_t n)
{
    int32_t s = 0;
    for (uint32_t i = count - n; i < count; i++) s += all[i];
    return s;
}

static void check_against_reference(uint32_t count)
{
    static const uint32_t ask[] = { 1u, 2u, 59u, 60u, 600u, 3599u, 3600u, 5000u };
    for (unsigned k = 0; k < sizeof ask / sizeof ask[0]; k++) {
        uint32_t n = ask[k] < count ? ask[k] : count;
        if (n > HIST_N) n = HIST_N;
        assert(history_sum(&h, ask[k]) == ref_sum(count, n));
        stats_t s;
        stats_last(&h, ask[k], &s);
        assert(s.n == n);
        if (n > 0u) {
            int16_t mn = all[count - 1u], mx = mn;
            for (uint32_t i = count - n; i < count; i++) { if (all[i] < mn) mn = all[i]; if (all[i] > mx) mx = all[i]; }
            assert(s.min == mn && s.max == mx);
        }
    }
    for (uint32_t a = 0; a < history_len(&h); a += 37u) assert(history_at(&h, a) == all[count - 1u - a]);
}

static void run(const char *name, uint32_t start_total, int16_t (*gen)(uint32_t), uint32_t n)
{
    history_init(&h, start_total);
    for (uint32_t i = 0; i < n; i++) {
        all[i] = gen(i);
        history_add(&h, all[i]);
        if (i < 20u || i % 97u == 0u || i + 1u == n) check_against_reference(i + 1u);
    }
    printf("  %-34s %5u samples: ok\n", name, n);
}

static uint32_t rnd = 1u;
static int16_t g_const(uint32_t i) { (void)i; return 215; }
static int16_t g_ramp(uint32_t i)  { return (int16_t)(-200 + (int32_t)(i % 1000u)); }
static int16_t g_rand(uint32_t i)  { (void)i; rnd = rnd * 1664525u + 1013904223u; return (int16_t)((int32_t)(rnd >> 22) - 200); }
static int16_t g_cold(uint32_t i)  { (void)i; return -200; }

static char lines[8][96];
static int  nlines;
static void grab(const char *s) { strncpy(lines[nlines], s, 95); nlines++; }

int main(void)
{
    puts("history and stats against a slow reference:");
    run("constant 21.5 C", 0u, g_const, 5000u);
    run("ramp -20.0 .. 79.9 C", 0u, g_ramp, 9000u);
    run("random -20.0 .. 82.3 C", 0u, g_rand, 12000u);
    run("totals start at 0xFFFFF000 (wrap)", 0xFFFFF000u, g_const, 8000u);
    run("negative values, totals wrap down", 5000u, g_cold, 8000u);

    history_init(&h, 0u);                                     /* the first hour: only 10 samples */
    for (int i = 0; i < 10; i++) history_add(&h, (int16_t)(200 + i));
    stats_t s; stats_last(&h, HIST_N, &s);
    assert(s.n == 10u && s.min == 200 && s.max == 209 && s.avg == 205);   /* 204.5 rounds to 205 */
    puts("  a report after 10 s uses the 10 samples: ok");

    ntc_status st;                                            /* table limits */
    (void)ntc_to_dC(100u, &st);  assert(st == NTC_BELOW);
    (void)ntc_to_dC(4000u, &st); assert(st == NTC_ABOVE);
    (void)ntc_to_dC(2000u, &st); assert(st == NTC_OK);
    puts("  NTC values below and above the table give a status: ok");

    for (int32_t v = -32768; v <= 32767; v++) {               /* dC_to_text against snprintf */
        char a[16], b[16];
        int m = v < 0 ? -v : v;
        snprintf(b, sizeof b, "%s%d.%d", v < 0 ? "-" : "", m / 10, m % 10);
        assert(dC_to_text(a, sizeof a, (int16_t)v) == strlen(b) && strcmp(a, b) == 0);
    }
    { char tiny[4]; assert(dC_to_text(tiny, sizeof tiny, 123) == 0u); }   /* "12.3" needs 5 */
    puts("  dC_to_text for every int16_t value: ok");

    { char b[8]; text_t t; text_start(&t, b, sizeof b); text_add(&t, "abcdefghij");
      assert(t.cut && strlen(b) == 7u && b[7] == '\0'); }
    puts("  text_t never writes past its buffer: ok");

    history_init(&h, 0u);
    for (int i = 0; i < 4000; i++) history_add(&h, (int16_t)(210 + (i / 600)));
    nlines = 0;
    report_print(&h, 0u, grab);
    for (int i = 0; i < nlines; i++) printf("  | %s\n", lines[i]);
    assert(nlines == 4 && strcmp(lines[0], "t = 4000 s   now 21.6 C") == 0);
    puts("chapter 3 project tests: all passed");
    return 0;
}
