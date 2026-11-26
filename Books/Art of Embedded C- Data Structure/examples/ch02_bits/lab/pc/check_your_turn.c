/* Chapter 2 labs — check your "Your turn" functions on the PC, no board needed.
 * It checks that each function gives the RIGHT RESULT. Only the board shows its time, and only the board
 * can show the race of Lab 2.3 (here the check runs the function with an "interrupt" at the worst moment).
 *
 *   cd examples/ch02_bits/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/bits.c -o check && ./check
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
static uint32_t rs = 31u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    {   int ok = 1;
        for (int i = 0; i < 100000 && ok; i++) { uint32_t x = rnd(); if (i & 1) x &= rnd(); ok = popcount_nibble_mine(x) == popcount_swar(x); }
        ok = ok && popcount_nibble_mine(0u) == 0 && popcount_nibble_mine(0xFFFFFFFFu) == 32;
        report("Lab 2.1 popcount_nibble_mine", ok, "a table of the 1s in 0..15; add nib[x & 15], shift x by 4; 8 times");
    }
    {   int ok = 1;
        for (int t = 0; t < 2000 && ok; t++) {
            seqwin_t w; seqwin_init(&w); uint32_t lost = 0; bool r;
            uint16_t s = (uint16_t)rnd(); uint8_t got[64];
            (void)seqwin_check(&w, s, &lost, &r);
            for (int i = 0; i < 64; i++) got[i] = 1;                       /* index i: number head - i */
            for (int i = 0; i < 90; i++) {
                uint16_t q = (uint16_t)(s + 1u + rnd() % 3u);
                for (uint16_t m = (uint16_t)(s + 1u); m != q; m++) { memmove(got + 1, got, 63); got[0] = 0; }
                memmove(got + 1, got, 63); got[0] = 1; s = q;
                (void)seqwin_check(&w, q, &lost, &r);
                if (rnd() % 4 == 0) { unsigned b = rnd() % 64u; if (!got[b]) { (void)seqwin_check(&w, (uint16_t)(s - b), &lost, &r); got[b] = 1; } }
            }
            uint16_t out[64], want[64]; size_t n = 0;
            for (int i = 63; i >= 0; i--) if (!got[i]) want[n++] = (uint16_t)(s - (unsigned)i);
            ok = holes_list_mine(&w, out) == n && memcmp(out, want, n * sizeof out[0]) == 0;
        }
        seqwin_t e; seqwin_init(&e); uint16_t o[64];
        report("Lab 2.2 holes_list_mine", ok && holes_list_mine(&e, o) == 0, "from head - 63 up to head: the numbers whose bit (s & 63) is 0; none before the first packet");
    }
    {   volatile uint32_t f = 0x25u; uint32_t a = ev_take_some_mine(&f, 0x04u);
        int ok = (a == 0x04u && f == 0x21u);
        report("Lab 2.3 ev_take_some_mine (the result)", ok, "return *f & mask, and leave *f & ~mask; read and write inside CRIT_ENTER/CRIT_EXIT");
        printf("    (only the board shows whether it is safe against the interrupt: menu 3 must lose 0 events)\n");
    }
    {   const uint8_t watt[16]  = { 5, 3, 2, 4, 6, 1, 7, 2, 3, 5, 4, 2, 6, 3, 1, 2 };
        const uint8_t value[16] = { 8, 6, 3, 5, 9, 2, 9, 4, 5, 7, 6, 3, 8, 4, 2, 3 };
        int ok = 1;
        for (unsigned n = 1; n <= 12 && ok; n++) for (uint32_t lim = 0; lim <= 40 && ok; lim += 3) {
            uint32_t a = best_loads(watt, value, n, lim), b = best_loads_gray_mine(watt, value, n, lim), va = 0, vb = 0, wb = 0;
            for (unsigned k = 0; k < n; k++) { if (a & (1u << k)) va += value[k]; if (b & (1u << k)) { vb += value[k]; wb += watt[k]; } }
            ok = va == vb && wb <= lim && b < (1u << n);
        }
        report("Lab 2.4 best_loads_gray_mine", ok, "step i flips bit k = bit_index(lowest_set(i)); add or subtract load k; keep the best that fits");
    }
    return fails ? 1 : 0;
}
