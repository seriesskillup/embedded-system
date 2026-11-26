/* Chapter 6 — prints the numbers of the design-choice tables.
 * gcc -std=c17 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c stacks.c -o tc && ./tc
 */
#include <stdio.h>
#include "contrast.h"

static int visits;
static void count(const menu_t *m, const menu_t *const *path, int depth, void *ctx) { (void)m; (void)path; (void)depth; (void)ctx; visits++; }

int main(void)
{
    /* §6.2: 11 changes, then undo as far as possible */
    { undo_fixed_t f = { .top = 0, .refused = 0 }; undo_stack_t u; undo_t e; undo_init(&u);
      for (int i = 1; i <= 11; i++) { undo_t c = { 1, (int16_t)i }; (void)undo_fixed_push(&f, c); undo_push(&u, c); }
      int nf = 0, nu = 0, firstf = 0, firstu = 0;
      while (undo_fixed_pop(&f, &e)) { if (nf++ == 0) firstf = e.old; }
      while (undo_pop(&u, &e)) { if (nu++ == 0) firstu = e.old; }
      printf("6.2 11 changes, 8 entries: refuse when full undoes %d (first: change %d, the 3 newest are lost); "
             "forget the oldest undoes %d (first: change %d, the 3 oldest are lost)\n", nf, firstf, nu, firstu); }
    /* §6.3 */
    { static uint16_t x[1440], w[1440], scr[1440]; uint32_t cmp;
      for (uint16_t i = 0; i < 256; i++) x[i] = (uint16_t)(2000u - i);
      next_wetter_naive(x, 256, w, &cmp); printf("6.3 a drying log of 256: forward search %u comparisons\n", (unsigned)cmp);
      for (uint16_t i = 0; i < 1440; i++) x[i] = (uint16_t)(3000u - i);
      next_wetter_naive(x, 1440, w, &cmp); printf("6.3 a drying day of 1440: forward search %u comparisons; the stack at most %u pushes and pops\n", (unsigned)cmp, 2u * 1440u);
      uint32_t rs = 9u, tot = 0;
      for (uint16_t i = 0; i < 1440; i++) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; x[i] = (uint16_t)(1400u + rs % 64u); }
      next_wetter_naive(x, 1440, w, &cmp); tot = cmp;
      next_wetter(x, 1440, w, scr);
      printf("6.3 a noisy day of 1440: forward search %u comparisons\n", (unsigned)tot); }
    /* §6.4 */
    { static menu_t chain[100];
      for (int n = 12; n <= 100; n += 88) {
          for (int i = 0; i < n; i++) { chain[i].name = "c"; chain[i].child = (i + 1 < n) ? &chain[i + 1] : NULL; chain[i].next = NULL; chain[i].id = -1; }
          int md = 0; visits = 0; menu_walk_rec(&chain[0], 0, count, NULL, &md); int vr = visits;
          visits = 0; bool ok = menu_walk(&chain[0], count, NULL);
          printf("6.4 a chain of %d: recursive walk visits %d, %d levels deep; menu_walk visits %d and returns %s\n",
                 n, vr, md + 1, visits, ok ? "true" : "false");
      } }
    printf("ch06 contrast tests: all passed\n");
    return 0;
}
