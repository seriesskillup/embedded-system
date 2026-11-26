/* Chapter 7 — shows where each weak version fails, with numbers for the book.
 * gcc -std=c17 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c lists.c -o c && ./c
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "contrast.h"

int main(void)
{
    /* 1. reverse without the save step */
    node_t n3 = { 3, NULL }, n2 = { 2, &n3 }, n1 = { 1, &n2 };
    node_t *h = list_reverse_nosave(&n1);
    int len = 0; for (node_t *p = h; p != NULL; p = p->next) len++;
    printf("reverse without save: list of 3 becomes a list of %d\n", len);
    assert(len == 1);

    /* 2. sorted array of 32 timers: moves for insert and cancel */
    static tarr_t t; t.n = 0;
    uint32_t moves_ins = 0, moves_cancel = 0, seed = 7u, dl[32];
    for (int i = 0; i < 32; i++) { seed = seed * 1103515245u + 12345u; dl[i] = seed >> 8; tarr_insert(&t, dl[i], &moves_ins); }
    for (int i = 0; i < 32; i += 2) assert(tarr_cancel(&t, dl[i], &moves_cancel));
    printf("sorted array, 32 inserts + 16 cancels: %u + %u element moves (a list moves none)\n", moves_ins, moves_cancel);

    /* 3. double free without the check: the same block is given out twice */
    static pool_t p;
    pool_init(&p);
    void *a = pool_alloc(&p);
    pool_free_nocheck(&p, a);
    pool_free_nocheck(&p, a);                     /* the bug */
    void *u1 = pool_alloc(&p), *u2 = pool_alloc(&p);
    printf("double free without check: two allocations return %s\n", (u1 == u2) ? "the SAME block" : "different blocks");
    assert(u1 == u2);
    pool_init(&p);
    a = pool_alloc(&p);
    assert(pool_free(&p, a) && !pool_free(&p, a));
    puts("double free with the check: refused");

    puts("ch07 contrast tests: all passed");
    return 0;
}
