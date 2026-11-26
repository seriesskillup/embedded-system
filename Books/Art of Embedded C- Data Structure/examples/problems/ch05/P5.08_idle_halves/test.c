/* P5.08 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 5u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    idle_pp_t p; uint8_t h;
    ipp_init(&p, 8);
    ipp_done(&p, 0, 8);
    CHECK(ipp_take(&p, &h) == 8 && h == 0); ipp_release(&p, 0);
    ipp_done(&p, 1, 3);
    CHECK(ipp_take(&p, &h) == 3 && h == 1);
    CHECK(ipp_take(&p, &h) == 0 && p.overruns == 0u);
    ipp_done(&p, 0, 5);                                             /* the DMA now writes half 1, still held */
    CHECK(p.overruns == 1u);
    ipp_release(&p, 1);
    CHECK(ipp_take(&p, &h) == 5 && h == 0); ipp_release(&p, 0);
    ipp_done(&p, 1, 1); CHECK(p.overruns == 1u && ipp_take(&p, &h) == 1 && h == 1); ipp_release(&p, 1);
    /* a model: the DMA alternates halves; the main loop takes and releases at random times */
    ipp_init(&p, 64); uint8_t dma = 0, held = 0xFF; uint32_t over = 0, want_next = 0; uint16_t lens[2] = { 0, 0 }; uint8_t ready = 0;
    for (int i = 0; i < 100000; i++) {
        uint32_t c = rnd() % 3u;
        if (c == 0u) {
            uint16_t n = (uint16_t)(1u + rnd() % 64u);
            if ((ready | (held != 0xFF ? (1u << held) : 0u)) & (1u << (dma ^ 1u))) over++;
            ready = (uint8_t)(ready | (1u << dma)); lens[dma] = n;
            ipp_done(&p, dma, n); dma ^= 1u;
            CHECK(p.overruns == over);
        } else if (c == 1u && held == 0xFF) {
            uint16_t got = ipp_take(&p, &h);
            if (ready & (1u << want_next)) { CHECK(got == lens[want_next] && h == want_next); held = (uint8_t)want_next; ready = (uint8_t)(ready & ~(1u << want_next)); want_next ^= 1u; }
            else CHECK(got == 0);
        } else if (c == 2u && held != 0xFF) { ipp_release(&p, held); ready = (uint8_t)(ready & ~(1u << held)); held = 0xFF; }   /* a refill during the hold is lost with it (an overrun) */
    }
    return check_report("P5.08");
}
