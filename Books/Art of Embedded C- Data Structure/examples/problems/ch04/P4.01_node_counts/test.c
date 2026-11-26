/* P4.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 9u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    volatile uint32_t rx[NODES]; uint32_t last[NODES], out[NODES];
    for (int i = 0; i < NODES; i++) { rx[i] = 0xFFFFFF00u + (uint32_t)i * 16u; last[i] = rx[i]; }
    uint64_t model[NODES] = { 0 }, got[NODES] = { 0 };
    for (int p = 0; p < 2000; p++) {
        for (int i = 0; i < NODES; i++) { uint32_t k = rnd() % 50u; rx[i] += k; model[i] += k; }
        per_node(rx, last, out);
        for (int i = 0; i < NODES; i++) got[i] += out[i];
    }
    int same = 1; for (int i = 0; i < NODES; i++) same = same && got[i] == model[i];
    CHECK(same);
    rx[3] = 5u; last[3] = 0xFFFFFFFEu; per_node(rx, last, out);
    CHECK(out[3] == 7u && last[3] == 5u);
    per_node(rx, last, out);
    CHECK(out[3] == 0u);
    return check_report("P4.01");
}
