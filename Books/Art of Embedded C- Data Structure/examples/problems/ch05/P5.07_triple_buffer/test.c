/* P5.07 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

/* a model: the DMA fills a buffer every 64 ticks; the CPU needs 'work' ticks per buffer, taking one when it is free */
static void stream(uint32_t blocks, const uint32_t *work, uint32_t *overruns, uint32_t *taken_in_order)
{
    tb_t t = { 0u, 0u, 0u }; uint8_t cur = 0, have = 0, expect = 0; uint32_t busy = 0, k = 0, inorder = 1;
    for (uint32_t tick = 1; tick <= blocks * 64u; tick++) {
        if (tick % 64u == 0u) { tb_dma_done(&t, cur); cur = (uint8_t)((cur + 1u) % 3u); }
        if (have && tick >= busy) { tb_release(&t, expect); expect = (uint8_t)((expect + 1u) % 3u); have = 0; }
        uint8_t i;
        if (!have && tb_take(&t, &i)) { if (i != expect) inorder = 0; have = 1; busy = tick + work[k++ % 8u]; }
    }
    *overruns = t.overruns; *taken_in_order = inorder;
}

int main(void)
{
    tb_t t = { 0u, 0u, 0u }; uint8_t i = 9;
    CHECK(!tb_take(&t, &i));
    tb_dma_done(&t, 0); tb_dma_done(&t, 1); CHECK(t.overruns == 0u);
    CHECK(tb_take(&t, &i) && i == 0);
    tb_dma_done(&t, 2); CHECK(t.overruns == 1u);                 /* the DMA starts on 0: still taken */
    tb_release(&t, 0); CHECK(tb_take(&t, &i) && i == 1); tb_release(&t, 1);
    CHECK(tb_take(&t, &i) && i == 2); tb_release(&t, 2); CHECK(!tb_take(&t, &i));
    uint32_t ov, ord;
    const uint32_t steady[8] = { 50, 50, 50, 50, 50, 50, 50, 50 };            /* always in time */
    stream(300, steady, &ov, &ord); CHECK(ov == 0u && ord);
    const uint32_t bursty[8] = { 100, 30, 30, 100, 30, 30, 40, 40 };         /* sometimes 100 > 64, average 50 */
    stream(300, bursty, &ov, &ord); CHECK(ov == 0u && ord);
    const uint32_t slow[8] = { 70, 70, 70, 70, 70, 70, 70, 70 };             /* always too slow */
    stream(300, slow, &ov, &ord); CHECK(ov > 0u);
    return check_report("P5.07");
}
