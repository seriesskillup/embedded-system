/* Chapter 7 labs — check your "Your turn" functions on the PC, no board needed.
 * It checks that each function gives the RIGHT RESULT. Only the board shows its time.
 *
 *   cd examples/ch07_lists/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/lists.c -o check && ./check
 *
 * In an online compiler, add check_your_turn.c, your_turn.c, your_turn.h, lists.c and lists.h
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
    uint32_t r = 2024u;
    int ok = 1;
    {
        static dtimer_t t[40]; static dlink_t head;
        for (int trial = 0; trial < 300 && ok; trial++) {
            dtimer_init_mine(&head);
            uint32_t base = next(&r);                                          /* crosses the wrap sometimes */
            for (int i = 0; i < 40; i++) { t[i].deadline = base + next(&r) % 100000u; t[i].id = (uint8_t)i; dtimer_insert_mine(&head, &t[i]); }
            for (int i = 0; i < 40; i += 3) dtimer_cancel_mine(&t[i]);
            int count = 0; uint32_t prev = base;
            for (dlink_t *l = head.next; l != &head && ok && count < 100; l = l->next) {
                dtimer_t *x = CONTAINER_OF(l, dtimer_t, link);
                ok = x->id % 3u != 0u && (int32_t)(x->deadline - prev) >= 0 && l->next->prev == l;
                prev = x->deadline; count++;
            }
            ok = ok && count == 40 - 14 && head.prev->next == &head;
        }
    }
    report("Lab 7.1 dtimer_*_mine", ok, "circular list with a head: insert before the first later timer; cancel: prev->next = next, next->prev = prev");

    ok = 1;                                                                    /* Lab 7.2 */
    {
        static gnode_t v[5]; static link_t dry; uint8_t ids[8];
        dry.next = NULL;
        ok = dry_ids_mine(&dry, ids, 8) == 0u;
        for (int i = 4; i >= 0; i--) { v[i].id = (uint8_t)(10 + i); v[i].dry_link.next = dry.next; dry.next = &v[i].dry_link; }
        ok = ok && dry_ids_mine(&dry, ids, 8) == 5u && ids[0] == 10u && ids[4] == 14u;
        ok = ok && dry_ids_mine(&dry, ids, 3) == 3u && ids[2] == 12u;
    }
    report("Lab 7.2 dry_ids_mine", ok, "for each link l of the dry list: CONTAINER_OF(l, gnode_t, dry_link)->id; stop at cap");

    ok = 1;                                                                    /* Lab 7.3 */
    {
        void *s16[16], *s64[16]; int n16 = 0, n64 = 0; int local;
        pools2_init_mine();
        for (;;) { void *p = pools2_alloc_mine(16u); if (p == NULL || n16 == 16) break; s16[n16++] = p; }
        for (;;) { void *p = pools2_alloc_mine(64u); if (p == NULL || n64 == 16) break; s64[n64++] = p; }
        ok = n16 >= 1 && n64 >= 1 && pools2_alloc_mine(65u) == NULL && pools2_alloc_mine(1u) == NULL;
        ok = ok && !pools2_free_mine(&local) && pools2_free_mine(s16[0]) && !pools2_free_mine(s16[0]);
        ok = ok && pools2_alloc_mine(8u) == s16[0];
        for (int i = 0; i < n16 && ok; i++) ok = pools2_free_mine(s16[i]);
        for (int i = 0; i < n64 && ok; i++) ok = pools2_free_mine(s64[i]);
        for (int i = 0; i < n16 && ok; i++) for (int j = 0; j < n64 && ok; j++) ok = s16[i] != s64[j];
    }
    report("Lab 7.3 pools2_*_mine", ok, "two pool_t-like pools; size <= 16 -> small pool, else <= 64 -> large pool; free: find the pool by address");

    printf("%s\n", fails ? "Fix the WRONG ones, then measure on the board." : "All correct. Now measure them on the board.");
    return fails ? 1 : 0;
}
