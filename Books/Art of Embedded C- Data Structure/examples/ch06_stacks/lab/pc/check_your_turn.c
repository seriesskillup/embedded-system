/* Chapter 6 labs — check your "Your turn" functions on the PC, no board needed.
 * It checks that each function gives the RIGHT RESULT. Only the board shows its time.
 *
 *   cd examples/ch06_stacks/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/stacks.c -o check && ./check
 *
 * In an online compiler, add check_your_turn.c, your_turn.c, your_turn.h, stacks.c and stacks.h
 * to one project and run it.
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

static uint32_t rs = 77u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

int main(void)
{
    {   /* Lab 6.1: against a model with two arrays */
        ur_t u; u.value = 0; u.nu = u.nr = 0;
        int16_t mu[64], mr[64], mv = 0; int nu = 0, nr = 0, ok = 1;
        for (int i = 0; i < 50000 && ok; i++) {
            uint32_t c = rnd() % 3u;
            if (c == 0u) { int16_t v = (int16_t)(rnd() % 1000u);
                ur_set_mine(&u, v);
                if (nu == UR_N) { memmove(mu, mu + 1, (UR_N - 1) * sizeof mu[0]); nu--; }
                mu[nu++] = mv; mv = v; nr = 0; }
            else if (c == 1u) { bool g = ur_undo_mine(&u); ok = (g == (nu > 0)); if (g) { mr[nr++] = mv; mv = mu[--nu]; } }
            else { bool g = ur_redo_mine(&u); ok = (g == (nr > 0)); if (g) { mu[nu++] = mv; mv = mr[--nr]; } }
            ok = ok && u.value == mv;
        }
        report("Lab 6.1 ur_*_mine (undo and redo)", ok, "set: push the old value on undo (forget the oldest), clear redo; undo: value -> redo, pop undo");
    }
    {   /* Lab 6.2 */
        static uint16_t x[300], w[300], m[300], scr[300]; int ok = 1;
        for (int t = 0; t < 2000 && ok; t++) {
            uint16_t n = (uint16_t)(1u + rnd() % 300u);
            for (uint16_t i = 0; i < n; i++) x[i] = (uint16_t)(1400u + rnd() % 32u);
            if (t == 0) for (uint16_t i = 0; i < n; i++) x[i] = (uint16_t)(2000u - i);
            next_wetter(x, n, w, scr); next_wetter_back_mine(x, n, m);
            ok = memcmp(w, m, n * sizeof w[0]) == 0;
        }
        report("Lab 6.2 next_wetter_back_mine (the result)", ok, "from the newest reading back: j = i + 1; if x[j] > x[i] stop; if wait[j] == 0 stop; else j += wait[j]");
    }
    {   /* Lab 6.3 */
        static menu_t ch[20];
        int ok = 1;
        for (int n = 1; n <= 20 && ok; n++) {
            for (int i = 0; i < n; i++) { ch[i].name = "c"; ch[i].child = (i + 1 < n) ? &ch[i + 1] : NULL; ch[i].next = NULL; ch[i].id = -1; }
            ok = menu_depth_mine(&ch[0]) == (n - 1 <= MENU_STACK_MAX ? n - 1 : -1);
        }
        static const menu_t a2 = { "A2", NULL, NULL, 2 }, a1 = { "A1", NULL, &a2, 1 }, b = { "B", NULL, NULL, 3 };
        static const menu_t a = { "A", &a1, &b, -1 }, root = { "R", &a, NULL, -1 };
        ok = ok && menu_depth_mine(&root) == 2 && menu_depth_mine(&b) == 0;
        report("Lab 6.3 menu_depth_mine", ok, "the walk of menu_walk; the depth of an item is top (its ancestors); -1 when a push would overflow");
    }
    return fails ? 1 : 0;
}
