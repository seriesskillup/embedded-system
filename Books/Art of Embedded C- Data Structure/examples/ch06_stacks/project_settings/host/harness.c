/* Chapter 6 project — the host harness of the settings console and the dry-spell watch.
 * One test per item of "What can go wrong" (§6.6). Bench time: one minute = 1 000 ms.
 *   cd examples/ch06_stacks/project_settings/host
 *   gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined -I../gateway/src harness.c io_fake.c \
 *       ../gateway/src/cfg.c ../gateway/src/stacks.c -o h && ./h
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "io_fake.h"

static int pass, fail;
#define CHECK(c) do { if (c) pass++; else { fail++; if (fail <= 10) printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)
#define MIN 1000u

static cfg_t g;
static void run(uint32_t ms) { for (uint32_t t = 0; t < ms; t++) { fake_ms++; cfg_poll(&g); } }
static void cmd(const char *s) { fake_type(s); run(1); }
static int count(const char *s) { int n = 0; for (const char *p = fake_out; (p = strstr(p, s)) != NULL; p++) n++; return n; }
static void reset(uint32_t ms) { fake_reset(ms); cfg_init(&g, &io_fake, MIN); }

int main(void)
{
    /* 1. show: one line per setting, with its full path, in tree order */
    reset(0u); cmd("show");
    CHECK(count(" = ") == 6 && strstr(fake_out, "radio.channel = 5\nradio.power = 14\nreport.period = 10\nalarm.level = 20\nalarm.spell = 10\nnode.timeout = 60\n") != NULL);

    /* 2. set: a wrong path, a value out of range, a word instead of a number: refused, nothing to undo */
    fake_out_clear(); cmd("set alarm.levl 22"); cmd("set alarm.level 99"); cmd("set alarm.level x"); cmd("set alarm 3"); cmd("undo");
    CHECK(count("ERR") == 4 && count("nothing to undo") == 1 && g.val[S_LEVEL] == 20 && undo_count(&g.undo) == 0u);

    /* 3. undo: the newest change first; after 11 changes, 8 can be undone and the 3 oldest are forgotten */
    fake_out_clear();
    for (int v = 21; v <= 31; v++) { char c[32]; sprintf(c, "set alarm.level %d", v); cmd(c); }
    CHECK(g.val[S_LEVEL] == 31 && undo_count(&g.undo) == 8u && g.undo.forgotten == 3u);
    for (int i = 0; i < 9; i++) cmd("undo");
    CHECK(g.val[S_LEVEL] == 23 && count("UNDO alarm.level = 30") == 1 && count("UNDO alarm.level = 23") == 1 && count("nothing to undo") == 1);
    cmd("set radio.power 3"); cmd("set report.period 20"); cmd("undo"); cmd("undo");
    CHECK(g.val[S_POWER] == 14 && g.val[S_PERIOD] == 10 && count("UNDO radio.power = 14") == 1);

    /* 4. a dry spell: 1500 for 3 min, then drier for 15 min, then wetter: one SPELL line, with the right length */
    reset(100000u);
    uint16_t seq[] = { 1500, 1500, 1500, 1480, 1470, 1470, 1460, 1450, 1450, 1440, 1440, 1430, 1430, 1420, 1420, 1410, 1410, 1400, 1520 };
    for (size_t i = 0; i < sizeof seq / sizeof seq[0]; i++) cfg_reading(&g, seq[i]);
    CHECK(count("SPELL") == 1 && count("SPELL 1500 or drier for 18 min, from minute 0; ended by 1520") == 1);
    fake_out_clear(); cmd("set alarm.spell 3");
    for (int i = 0; i < 4; i++) cfg_reading(&g, 1510);                       /* 1510 x4: 1520 is still open */
    cfg_reading(&g, 1515);                                                   /* ends the 1510s: 4 min */
    CHECK(count("SPELL 1510 or drier for 4 min") == 1 && count("SPELL") == 1);
    cfg_reading(&g, 1505); cfg_reading(&g, 1506);                            /* 1 min: shorter than 3, no line */
    CHECK(count("SPELL") == 1);

    /* 5. a field that only dries for 100 minutes: the stack keeps 64, forgets 36, and one wet reading ends them */
    reset(200000u);
    for (uint16_t i = 0; i < 100; i++) cfg_reading(&g, (uint16_t)(2000u - i));
    CHECK(g.top - g.bottom == SPELL_N && g.forgotten == 36u && g.depth_max == SPELL_N);
    fake_out_clear(); cmd("spell");
    CHECK(count("OPEN 64 readings") == 1 && count("the oldest: 1964 since minute 36 (64 min)") == 1);
    cfg_reading(&g, 2100);
    CHECK(count("SPELL 1964 or drier for 64 min, from minute 36; ended by 2100 (63 shorter ended too)") == 1 && g.top - g.bottom == 1u);

    /* 6. the clock wraps: one reading per minute and the heartbeat, from 0xFFFFF000 ms, for 30 bench minutes */
    reset(0xFFFFF000u); fake_moisture = 1500;
    run(30u * MIN);
    CHECK(g.minute == 30u && fake_led_toggles == 60u);

    /* 7. 20 000 random readings: every SPELL line is the longest spell its reading ends, checked against the
     *    batch monotonic stack of stacks.c on the same readings (random readings keep fewer than 64 open) */
    reset(300000u); fake_out_clear();
    static uint16_t x[20000], w[20000], scr[20000];
    srand(7); g.val[S_SPELL] = 6;
    for (int i = 0; i < 20000; i++) { x[i] = (uint16_t)(1000 + rand() % 3000); cfg_reading(&g, x[i]); }
    next_wetter(x, 20000, w, scr);
    static uint32_t longest[20000]; int want = 0;
    for (int j = 0; j < 20000; j++) if (w[j]) { int i = j + w[j]; if ((uint32_t)w[j] > longest[i]) longest[i] = w[j]; }
    for (int i = 0; i < 20000; i++) if (longest[i] >= 6u) want++;
    CHECK(g.forgotten == 0u && count("SPELL") == want && want > 0);
    printf("20 000 noisy readings: %d spells of 6 minutes or more, at most %u readings open at once\n", want, (unsigned)g.depth_max);

    printf("settings console harness: %d of %d checks passed\n", pass, pass + fail);
    printf("sizeof(cfg_t) = %zu bytes: open readings %zu, undo %zu, the rest %zu\n", sizeof g, sizeof g.open, sizeof g.undo,
           sizeof g - sizeof g.open - sizeof g.undo);
    return fail ? 1 : 0;
}
