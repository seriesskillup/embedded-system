/* P4.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static void (*isr_fn)(void);
static uint32_t fire_at, n_loads;                /* the interrupt runs inside the fire_at-th call of rd() */
uint32_t rd(const volatile uint32_t *p)
{
    if (isr_fn && ++n_loads == fire_at) isr_fn();
    return *p;
}
static void fire(void (*f)(void), uint32_t at) { isr_fn = f; fire_at = at; n_loads = 0; }
static tim16_t g; static uint16_t hw; static uint32_t calls, wrap_at;
static void tick_wrap(void) { hw = 0u; g.ovf = g.ovf + 1u; }      /* the counter wraps; the interrupt runs at once */
static uint16_t cnt(void) { if (++calls == wrap_at) tick_wrap(); return hw; }
static void isr_wrap(void) { tick_wrap(); }

int main(void)
{
    g.cnt = cnt;
    for (uint32_t at = 0; at <= 6; at++)                      /* the wrap inside the at-th rd() */
        for (uint32_t c_at = 0; c_at <= 3; c_at++) {          /* or inside the c_at-th cnt() */
            if (at && c_at) continue;
            g.ovf = 4u; hw = 65535u; calls = 0; wrap_at = c_at;
            fire(at ? isr_wrap : 0, at);
            uint32_t v = us32_now(&g);
            CHECK(v == (4u << 16) + 65535u || v == (5u << 16));
        }
    fire(0, 0); g.ovf = 0x10u; hw = 1234u; calls = 0; wrap_at = 0;
    CHECK(us32_now(&g) == 0x100000u + 1234u);
    return check_report("P4.04");
}
