/* P4.03 — tests. Build and run:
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
static total64_t g;
static void isr_add32(void) { uint32_t lo = g.lo + 32u; g.lo = lo; if (lo < 32u) g.hi = g.hi + 1u; }
static uint64_t val(void) { return ((uint64_t)g.hi << 32) | g.lo; }

int main(void)
{
    for (uint32_t at = 0; at <= 6; at++) {                    /* 0: no interrupt; else inside the at-th rd() */
        g.lo = 0xFFFFFFF0u; g.hi = 2u;
        uint64_t before = val();
        fire(isr_add32, at);
        uint64_t v = total_read(&g);
        CHECK(v == before || v == before + 32u);
    }
    for (uint32_t at = 1; at <= 6; at++) {                    /* far from the carry: still right */
        g.lo = 100u; g.hi = 0u; fire(isr_add32, at);
        uint64_t v = total_read(&g);
        CHECK(v == 100u || v == 132u);
    }
    fire(0, 0); g.lo = 7u; g.hi = 1u;
    CHECK(total_read(&g) == 0x100000007ull);
    return check_report("P4.03");
}
