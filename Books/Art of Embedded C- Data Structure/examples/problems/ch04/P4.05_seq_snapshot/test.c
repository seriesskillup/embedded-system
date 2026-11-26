/* P4.05 — tests. Build and run:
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
static snap_t g;
static void isr_packet(void)                                 /* packet k: moisture 1000 + k, battery 3000 + 2k */
{
    uint32_t k = g.seq + 1u;
    g.gen = g.gen + 1u; g.seq = k; g.moisture = 1000u + k; g.battery_mv = 3000u + 2u * k; g.gen = g.gen + 1u;
}

int main(void)
{
    uint32_t restarts = 0;
    for (uint32_t at = 0; at <= 8; at++) {
        g.gen = 10u; g.seq = 7u; g.moisture = 1007u; g.battery_mv = 3014u;
        fire(isr_packet, at);
        reading_t c; restarts += snap_read(&g, &c);
        CHECK(c.moisture == 1000u + c.seq && c.battery_mv == 3000u + 2u * c.seq && (c.seq == 7u || c.seq == 8u));
    }
    CHECK(restarts >= 3u);                                    /* an interrupt inside the copy must start it again */
    fire(0, 0); reading_t c;
    CHECK(snap_read(&g, &c) == 0u);
    return check_report("P4.05");
}
