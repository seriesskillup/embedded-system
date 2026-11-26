/* Chapter 4 labs — check your "Your turn" functions on the PC, no board needed.
 * It checks that each function gives the RIGHT RESULT. Only the board shows whether it survives a real interrupt
 * (Lab 4.3: the PC check cannot cut your copy in the middle) and what it costs.
 *
 *   cd examples/ch04_shared/lab/pc
 *   gcc -std=c17 -Wall -I../src -I. check_your_turn.c ../src/your_turn.c ../src/shared.c irq_model.c -o check && ./check
 *
 * In an online compiler, add check_your_turn.c, your_turn.c, your_turn.h, shared.c, shared.h, shared_cfg.h,
 * irq_model.c and irq_model.h to one project and run it.
 */
#include <stdio.h>
#include <string.h>
#include "your_turn.h"

static int fails;
static void report(const char *lab, int ok, const char *hint)
{
    printf("%-44s %s\n", lab, ok ? "correct" : "WRONG");
    if (!ok) { printf("    hint: %s\n", hint); fails++; }
}

static uint32_t rs = 4u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    {   /* Lab 4.1: random steps of 0 ... 40 000 counts, across many wraps of 65 536 */
        volatile uint16_t n = 65000u; uint16_t last = n; int ok = 1;
        for (int i = 0; i < 100000 && ok; i++) {
            uint16_t step = (uint16_t)(rnd() % 40001u);
            n = (uint16_t)(n + step);
            ok = cnt16_since_mine(&n, &last) == step;
        }
        report("Lab 4.1 cnt16_since_mine", ok, "(uint16_t)(now - last): the cast takes the difference modulo 65 536");
    }
    {   /* Lab 4.2: a clock that advances by up to 2^31 - 1 between calls */
        ext_t e = { 0, 0 }; uint64_t model = 0; int ok = 1;
        for (int i = 0; i < 100000 && ok; i++) {
            uint32_t step = rnd() & 0x7FFFFFFFu;
            if (i % 3 == 0) step &= 0xFFFu;
            model += step;
            ok = ext_now_mine(&e, (uint32_t)model) == model;
        }
        report("Lab 4.2 ext_now_mine", ok, "if now32 < last, the clock wrapped: hi++; then last = now32; return hi:now32");
    }
    {   /* Lab 4.3: the result only (the board checks the race) */
        rxstat_t s = { 7u, 140u, 2u, 70u }, c;
        rxstat_copy_twice_mine(&s, &c);
        report("Lab 4.3 rxstat_copy_twice_mine (the result)", memcmp(&s, &c, sizeof s) == 0, "copy a; copy b; while they differ: a = b, copy b again");
    }
    {   /* Lab 4.4: put, put, take, take in order; a third put is refused; random puts and takes against a model */
        mail2_t m; memset(&m, 0, sizeof m);
        uint8_t p[MAIL_MAX], out[MAIL_MAX]; int ok = 1;
        uint32_t next_put = 1, next_take = 1, inside = 0;
        for (int i = 0; i < 100000 && ok; i++) {
            if (rnd() & 1u) {
                uint8_t n = (uint8_t)(next_put % 31u + 1u); memset(p, (int)(next_put & 0xFFu), n);
                bool g = mail2_isr_put_mine(&m, p, n);
                ok = g == (inside < 2u);
                if (g) { next_put++; inside++; }
            } else {
                uint8_t n = mail2_take_mine(&m, out);
                ok = (n != 0u) == (inside > 0u);
                if (n) { ok = ok && n == (uint8_t)(next_take % 31u + 1u) && out[0] == (uint8_t)next_take && out[n - 1u] == (uint8_t)next_take; next_take++; inside--; }
            }
        }
        report("Lab 4.4 mail2_*_mine", ok, "put into slot wi if it is empty, then wi ^= 1; take from slot ri if it is full, then ri ^= 1");
    }
    return fails ? 1 : 0;
}
