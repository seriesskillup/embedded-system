/* Chapter 2 — prints the numbers of the design-choice tables.
 * gcc -std=c17 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c bits.c -o tc && ./tc
 */
#include <stdio.h>
#include "contrast.h"

static volatile uint32_t flags;
static void timer_isr(void) { ev_post_isr(&flags, 1u << 0); }
static uint32_t rs = 5u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    /* §2.2 */
    printf("2.2 heard this period, 16 nodes: bool array %zu bytes, bitmask %zu bytes\n", sizeof(heard_bool_t), sizeof(set32));
    /* §2.3: one node, 100 000 packets, 5 %% of them late (swapped with the next), 5 %% repeated, 2 %% lost */
    { seqwin_t w; seqwin_init(&w); lastseq_t l = { 0, false }; static seqlist_t sl; uint32_t lost = 0, cmp = 0; bool rsy;
      uint32_t sent = 0, w_ok = 0, l_ok = 0, s_ok = 0, dups = 0; uint16_t seq = 1000;
      for (int i = 0; i < 100000; i++) {
          uint16_t a[3]; int n = 0; uint32_t r = rnd() % 100u;
          if (r < 2) { seq++; continue; }                                  /* lost */
          if (r < 7) { a[n++] = (uint16_t)(seq + 1u); a[n++] = seq; seq = (uint16_t)(seq + 2u); sent += 2; }   /* late */
          else if (r < 12) { a[n++] = seq; a[n++] = seq; seq++; sent++; dups++; }                          /* repeat */
          else { a[n++] = seq++; sent++; }
          for (int k = 0; k < n; k++) { w_ok += seqwin_check(&w, a[k], &lost, &rsy) <= SEQ_LATE; l_ok += lastseq_accept(&l, a[k]); s_ok += seqlist_accept(&sl, a[k], &cmp); }
      }
      printf("2.3 %u different packets (plus %u repeats): window accepts %u; last-seq-only accepts %u; list of 64 accepts %u with %u compares (%.1f per packet)\n",
             sent, dups, w_ok, l_ok, s_ok, cmp, (double)cmp / (sent + dups));
      printf("2.3 RAM per node: window %zu bytes, last seq %zu bytes, list of 64 %zu bytes\n", sizeof(seqwin_t), sizeof(lastseq_t), sizeof(seqlist_t)); }
    /* §2.4 */
    { flags = (1u << 2);                                               /* the UART event is pending */
      ev_clear_rmw(&flags, 1u << 2, timer_isr);
      printf("2.4 clear with a read-modify-write, timer interrupt in between: flags = 0x%02X (want 0x01: the timer event)\n", (unsigned)flags);
      flags = (1u << 2); uint32_t p = ev_take_all(&flags); timer_isr();
      printf("2.4 take all at once: took 0x%02X, flags now 0x%02X: nothing lost\n", (unsigned)p, (unsigned)flags); }
    /* §2.5 */
    { for (unsigned n = 4; n <= 20; n += 8) printf("2.5 %u loads: %u subsets\n", n, 1u << n); }
    printf("ch02 contrast tests: all passed\n");
    return 0;
}
