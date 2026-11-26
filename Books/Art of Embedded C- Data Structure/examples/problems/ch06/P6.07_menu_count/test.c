/* P6.07 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <stdint.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    static item_t it[5000];
    CHECK(menu_count((const item_t *)0) == 0u);
    /* Root -> {A -> {A1, A2}, B} */
    it[0] = (item_t){ &it[1], 0 }; it[1] = (item_t){ &it[3], &it[2] }; it[2] = (item_t){ 0, 0 };
    it[3] = (item_t){ 0, &it[4] }; it[4] = (item_t){ 0, 0 };
    CHECK(menu_count(&it[0]) == 5u);
    CHECK(menu_count(&it[1]) == 4u);            /* A, its two sub-items, and B */
    /* one level of 5000 items: a loop over next, no deep recursion */
    for (int i = 0; i < 5000; i++) it[i] = (item_t){ 0, i < 4999 ? &it[i + 1] : 0 };
    CHECK(menu_count(&it[0]) == 5000u);
    /* random menus of 8 levels */
    uint32_t r = 9u;
    for (int t = 0; t < 200; t++) {
        size_t n = 1u + (size_t)(t % 300), lvl[5000];
        for (size_t i = 0; i < n; i++) it[i] = (item_t){ 0, 0 };
        lvl[0] = 0;
        size_t last_at[9] = {0};
        for (size_t i = 1; i < n; i++) {        /* item i: a sub-item of the last item one level up */
            r = r * 1664525u + 1013904223u;
            size_t L = 1u + (r >> 24) % 8u;
            if (L > lvl[i - 1] + 1u) L = lvl[i - 1] + 1u;
            lvl[i] = L;
            item_t *parent = &it[last_at[L - 1]];
            if (parent->child == 0) parent->child = &it[i];
            else { item_t *s = (item_t *)parent->child; while (s->next) s = (item_t *)s->next; s->next = &it[i]; }
            last_at[L] = i;
        }
        CHECK(menu_count(&it[0]) == n);
    }
    return check_report("P6.07");
}
