/* Chapter 1 labs — your turn. Write your code in these functions; the labs call them (menu 1 ... 3).
 * The guidelines are in the Lab Manual, Chapter 1. Check them on the PC first: pc/check_your_turn.c. */
#include "your_turn.h"

size_t bin_find_mine(const uint32_t *a, size_t n, uint32_t key)
{
    for (size_t i = 0; i < n; i++) if (a[i] == key) return i;   /* your code: this is O(n) */
    return n;
}

unsigned pool_free_mine(const pool32_t *p)
{
    (void)p;
    return 0u;                                                  /* your code */
}

size_t struct_size_mine(const uint8_t *sz, size_t n)
{
    size_t s = 0;
    for (size_t i = 0; i < n; i++) s += sz[i];                  /* your code: no padding yet */
    return s;
}
