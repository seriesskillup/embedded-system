/* Chapter 5 labs — check your "Your turn" functions on the PC, no board needed.
 * It checks that each function gives the RIGHT RESULT. Only the board shows its time.
 *
 *   cd examples/ch05_rings/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/rings.c -o check && ./check
 *
 * In an online compiler, add check_your_turn.c, your_turn.c, your_turn.h, rings.c, rings.h and rings_cfg.h
 * to one project and run it.
 */
#include <stdio.h>
#include "your_turn.h"

static int fails;
static void report(const char *lab, int ok, const char *hint)
{
    printf("%-44s %s\n", lab, ok ? "correct" : "WRONG");
    if (!ok) { printf("    hint: %s\n", hint); fails++; }
}

static uint32_t next(uint32_t *r) { *r = *r * 1664525u + 1013904223u; return *r ^ (*r >> 13); }

int main(void)
{
    uint32_t rs = 2026u;
    {   /* Lab 5.1: against a model, 20 000 random operations */
        static iring_t r; iring_init_mine(&r);
        uint8_t model[64]; uint32_t mh = 0, mt = 0, v = 0; uint8_t b; int ok = 1;
        for (int i = 0; i < 20000 && ok; i++) {
            if (next(&rs) & 1u) { bool p = iring_put_mine(&r, (uint8_t)v); ok = (p == (mh - mt < 63u)); if (p) { model[mh++ & 63u] = (uint8_t)v; v++; } }
            else { bool g = iring_get_mine(&r, &b); ok = (g == (mh != mt)); if (g) ok = ok && b == model[mt++ & 63u]; }
        }
        report("Lab 5.1 iring_*_mine (one slot empty)", ok, "full when (head + 1) % 64 == tail; empty when head == tail; data before the index");
    }
    {   /* Lab 5.2 */
        static evlog_t l; ev_t out[EV_N]; int ok = 1;
        ev_init(&l, EV_OVERWRITE);
        for (uint16_t n = 0; n < 60u && ok; n++) {
            for (size_t k = 0; k <= EV_N + 2u && ok; k++) {
                size_t want = k < n ? k : n; if (want > EV_N) want = EV_N;
                uint32_t wr0 = l.wr, rd0 = l.rd;
                ok = ev_newest_mine(&l, k, out) == want && l.wr == wr0 && l.rd == rd0;
                for (size_t i = 0; i < want && ok; i++) ok = out[i].arg == (uint16_t)(n - want + i);
            }
            ev_t x = { n, 1u, 0u, n }; (void)ev_put(&l, &x);
        }
        report("Lab 5.2 ev_newest_mine", ok, "k = min(k, wr - rd); out[i] = buf[(wr - k + i) & (EV_N - 1)]; change nothing");
    }
    {   /* Lab 5.3 */
        static ring_t r; uint8_t src[80], b; int ok = 1;
        for (int i = 0; i < 80; i++) src[i] = (uint8_t)(3 * i + 1);
        for (int trial = 0; trial < 2000 && ok; trial++) {
            r.wr = r.rd = next(&rs); uint32_t pre = next(&rs) % 65u;
            for (uint32_t i = 0; i < pre; i++) (void)rb_put(&r, 0xEEu);
            uint32_t n = next(&rs) % 80u, want = n < RB_N - pre ? n : RB_N - pre;
            uint32_t wr0 = r.wr;
            ok = rb_put_block_mine(&r, src, n) == want && r.wr == wr0 + want;
            for (uint32_t i = 0; i < pre && ok; i++) ok = rb_get(&r, &b) && b == 0xEEu;
            for (uint32_t i = 0; i < want && ok; i++) ok = rb_get(&r, &b) && b == src[i];
            ok = ok && !rb_get(&r, &b);
        }
        report("Lab 5.3 rb_put_block_mine", ok, "room = RB_N - (wr - rd); copy min(n, room) bytes; then ONE store wr = wr + n");
    }
    report("Lab 5.4 pp_budget_us_mine", pp_budget_us_mine(128u, 20u, 30u) == 1792u && pp_budget_us_mine(256u, 250u, 0u) == 64000u,
           "half_bytes x byte_us is the half period; keep (100 - margin) percent of it");
    return fails ? 1 : 0;
}
