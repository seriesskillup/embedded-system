/* P5.06 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 11u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    span_ring_t r; spans_t s;
    r.rd = 14u; r.wr = 19u;
    CHECK(rb_spans(&r, &s) == 5u && s.ptr[0] == &r.buf[14] && s.len[0] == 2u && s.ptr[1] == &r.buf[0] && s.len[1] == 3u);
    r.rd = 3u; r.wr = 9u;
    CHECK(rb_spans(&r, &s) == 6u && s.ptr[0] == &r.buf[3] && s.len[0] == 6u && s.len[1] == 0u);
    r.rd = r.wr = 0xFFFFFFF5u;
    CHECK(rb_spans(&r, &s) == 0u && s.len[0] == 0u && s.len[1] == 0u);
    for (int t = 0; t < 100000; t++) {
        uint32_t rd = rnd(), cnt = rnd() % (SP_N + 1u); r.rd = rd; r.wr = rd + cnt;
        for (uint32_t i = 0; i < cnt; i++) r.buf[(rd + i) % SP_N] = (uint8_t)(i + 1u);
        uint32_t tot = rb_spans(&r, &s);
        CHECK(tot == cnt && s.len[0] + s.len[1] == cnt);
        uint32_t k = 1;
        for (int p = 0; p < 2; p++) for (uint32_t i = 0; i < s.len[p]; i++) CHECK(s.ptr[p][i] == (uint8_t)k++);
        if (s.len[1]) CHECK(s.ptr[1] == r.buf && s.ptr[0] + s.len[0] == r.buf + SP_N);
        uint32_t n = rnd() % (SP_N + 3u);
        rb_consume(&r, n);
        CHECK(r.rd == rd + (n < cnt ? n : cnt) && r.wr == rd + cnt);
    }
    return check_report("P5.06");
}
