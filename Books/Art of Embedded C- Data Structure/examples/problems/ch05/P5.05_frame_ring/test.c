/* P5.05 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 7u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    frame_ring_t r; uint8_t p[40], out[40];
    for (int i = 0; i < 40; i++) p[i] = (uint8_t)(i + 1);
    r.wr = r.rd = 0u;
    CHECK(fr_put(&r, p, 10) && fr_put(&r, p, 20) && !fr_put(&r, p, 32));
    CHECK(r.wr - r.rd == 32u);                                      /* the refused packet left nothing behind */
    CHECK(fr_get(&r, out, 40) == 10 && memcmp(out, p, 10) == 0);
    CHECK(fr_get(&r, out, 10) == 0 && r.wr - r.rd == 21u);          /* too long for out: stays in the ring */
    CHECK(fr_get(&r, out, 40) == 20 && memcmp(out, p, 20) == 0 && fr_get(&r, out, 40) == 0);
    /* against a model, across the 2^32 wrap */
    uint8_t mlen[64]; int mh = 0, mt = 0; uint32_t used = 0; uint8_t tag = 0;
    r.wr = r.rd = 0xFFFFFF00u;
    for (int i = 0; i < 200000; i++) {
        if (rnd() % 2u) {
            uint8_t n = (uint8_t)(1u + rnd() % 32u);
            for (int k = 0; k < n; k++) p[k] = (uint8_t)(tag + k);
            bool fit = used + n + 1u <= FR_N; uint32_t wr0 = r.wr;
            bool ok = fr_put(&r, p, n);
            CHECK(ok == fit);
            if (ok) { CHECK(r.wr == wr0 + n + 1u); mlen[mh++ & 63] = n; used += n + 1u; tag = (uint8_t)(tag + 1u); }
            else CHECK(r.wr == wr0);
        } else {
            size_t got = fr_get(&r, out, 40);
            if (mh == mt) CHECK(got == 0);
            else { uint8_t n = mlen[mt++ & 63]; CHECK(got == n); used -= n + 1u; for (int k = 1; k < n; k++) CHECK(out[k] == (uint8_t)(out[0] + k)); }
        }
        CHECK(r.wr - r.rd == used);
    }
    return check_report("P5.05");
}
