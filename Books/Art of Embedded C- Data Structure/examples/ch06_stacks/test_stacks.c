/* Chapter 6 — host-test of the stacks.
 * gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_stacks.c stacks.c contrast.c -o t && ./t
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "stacks.h"
#include "contrast.h"

static uint32_t rs = 4242u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }

static char order[256]; static int n_order;
static void rec(const menu_t *m, const menu_t *const *path, int depth, void *ctx)
{ (void)path; (void)ctx; n_order += sprintf(order + n_order, "%s%d ", m->name, depth); }

int main(void)
{
    /* §6.2 the plain stack */
    uint16_t buf[3]; stack16_t s = { buf, 3, 0 }; uint16_t v;
    assert(stk_push(&s, 30) && stk_push(&s, 25) && stk_push(&s, 40) && !stk_push(&s, 1));
    assert(stk_pop(&s, &v) && v == 40 && stk_pop(&s, &v) && v == 25 && stk_pop(&s, &v) && v == 30 && !stk_pop(&s, &v));

    /* §6.2 the undo stack: the newest first; when full, the oldest is forgotten */
    undo_stack_t u; undo_t e; undo_init(&u);
    for (int i = 0; i < 11; i++) undo_push(&u, (undo_t){ (uint8_t)i, (int16_t)(100 + i) });
    assert(undo_count(&u) == UNDO_N && u.forgotten == 3u);
    for (int i = 10; i >= 3; i--) { assert(undo_pop(&u, &e) && e.id == i && e.old == 100 + i); }
    assert(!undo_pop(&u, &e));
    undo_push(&u, (undo_t){ 7, -5 }); assert(undo_pop(&u, &e) && e.old == -5);
    /* against a model: 100 000 random pushes and pops */
    { int16_t model[UNDO_N]; int mn = 0; undo_init(&u);
      for (int i = 0; i < 100000; i++) {
          if (rnd() % 3u) { int16_t x = (int16_t)rnd(); undo_push(&u, (undo_t){ 1, x });
                            if (mn == (int)UNDO_N) { memmove(model, model + 1, sizeof model - sizeof model[0]); mn--; } model[mn++] = x; }
          else { bool ok = undo_pop(&u, &e); assert(ok == (mn > 0)); if (ok) assert(e.old == model[--mn]); }
          assert(undo_count(&u) == (uint32_t)mn);
      } }

    /* §6.3 the three ways agree */
    uint16_t x[300], w1[300], w2[300], w3[300], scr[300]; uint32_t cmp;
    const uint16_t ex[] = { 1500, 1450, 1470, 1460, 1520, 1400, 1550 };
    next_wetter(ex, 7, w1, scr);
    const uint16_t want[] = { 4, 1, 2, 1, 2, 1, 0 };
    assert(memcmp(w1, want, sizeof want) == 0);
    for (int t = 0; t < 5000; t++) {
        uint16_t n = (uint16_t)(1u + rnd() % 300u);
        for (uint16_t i = 0; i < n; i++) x[i] = (uint16_t)(1400u + rnd() % 64u);
        next_wetter(x, n, w1, scr); next_wetter_back(x, n, w2); next_wetter_naive(x, n, w3, &cmp);
        assert(memcmp(w1, w2, n * sizeof w1[0]) == 0 && memcmp(w1, w3, n * sizeof w1[0]) == 0);
    }
    for (uint16_t i = 0; i < 256; i++) x[i] = (uint16_t)(2000u - i);          /* a field that only dries */
    next_wetter_naive(x, 256, w3, &cmp); assert(cmp == 32640u);

    /* §6.4 the walk, against the recursive reference */
    static const menu_t a2 = { "A2", NULL, NULL, 2 }, a1 = { "A1", NULL, &a2, 1 }, b = { "B", NULL, NULL, 3 };
    static const menu_t a = { "A", &a1, &b, -1 }, root = { "R", &a, NULL, -1 };
    n_order = 0; assert(menu_walk(&root, rec, NULL));
    char got[256]; strcpy(got, order);
    int md = 0; n_order = 0; menu_walk_rec(&root, 0, rec, NULL, &md);
    assert(strcmp(got, order) == 0 && strcmp(got, "R0 A1 A12 A22 B1 ") == 0 && md == 2);
    static menu_t chain[20];
    for (int i = 0; i < 20; i++) { chain[i].name = "c"; chain[i].child = (i + 1 < 20) ? &chain[i + 1] : NULL; chain[i].next = NULL; chain[i].id = -1; }
    n_order = 0; assert(!menu_walk(&chain[0], rec, NULL));                  /* 20 levels: refused at 8 */
    chain[8].child = NULL; n_order = 0; assert(menu_walk(&chain[0], rec, NULL));  /* 9 items: depth 8 fits */
    assert(menu_find(&root, "A.A2") == &a2 && menu_find(&root, "B") == &b && menu_find(&root, "A") == &a);
    assert(menu_find(&root, "A.A3") == NULL && menu_find(&root, "AA") == NULL && menu_find(&root, "A.A2.x") == NULL);
    printf("ch06 tests: all passed\n");
    return 0;
}
