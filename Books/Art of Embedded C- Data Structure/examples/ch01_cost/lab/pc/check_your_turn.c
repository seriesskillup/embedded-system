/* Chapter 1 labs — check your "Your turn" functions on the PC, no board needed.
 *   cd examples/ch01_cost/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/costs.c -o check && ./check
 * The first check sees only the result: the board shows whether your search is O(log n).
 */
#include <stdio.h>
#include "your_turn.h"

static int fails;
static void report(const char *lab, int ok, const char *hint)
{
    printf("%-44s %s\n", lab, ok ? "correct" : "WRONG");
    if (!ok) { printf("    hint: %s\n", hint); fails++; }
}

typedef struct { uint8_t a; uint16_t b; uint8_t c; } s121;
typedef struct { uint16_t a; uint8_t b; } s21;
typedef struct { uint8_t a, b, c; } s111;
typedef struct { uint8_t a; uint32_t b; uint16_t c; uint8_t d; } s1421;

int main(void)
{
    static uint32_t a[1024];
    for (uint32_t i = 0; i < 1024u; i++) a[i] = 0x2F31A000u + 16u * i;
    int ok = 1;
    for (size_t n = 0; n <= 1024u && ok; n++)
        for (size_t i = 0; i < n && ok; i += 13u) ok = bin_find_mine(a, n, a[i]) == i && bin_find_mine(a, n, a[i] + 1u) == n && bin_find_mine(a, n, 0u) == n;
    report("Lab 1.1 bin_find_mine (the result)", ok, "the lower bound of §1.2, then check lo < n && a[lo] == key");

    pool32_t p; pool_init(&p); void *x[64]; int ok2 = pool_free_mine(&p) == 64u;
    for (int i = 0; i < 64; i++) { x[i] = pool_get(&p); ok2 = ok2 && pool_free_mine(&p) == (unsigned)(63 - i); }
    for (int i = 0; i < 64; i += 2) pool_put(&p, x[i]);
    ok2 = ok2 && pool_free_mine(&p) == 32u;
    report("Lab 1.2 pool_free_mine", ok2, "start at head; follow next[] until the index is POOL_BLOCKS; count the steps");

    static const uint8_t f1[] = { 1, 2, 1 }, f2[] = { 2, 1 }, f3[] = { 1, 1, 1 }, f4[] = { 1, 4, 2, 1 }, f5[] = { 4 }, f6[] = { 1, 4, 1, 4, 2 };
    int ok3 = struct_size_mine(f1, 3) == sizeof(s121) && struct_size_mine(f2, 2) == sizeof(s21) && struct_size_mine(f3, 3) == sizeof(s111)
           && struct_size_mine(f4, 4) == sizeof(s1421) && struct_size_mine(f5, 1) == 4u && struct_size_mine(f6, 5) == sizeof(rec_mixed_t)
           && struct_size_mine(f1, 0) == 0u;
    report("Lab 1.3 struct_size_mine", ok3, "for each field: round the offset up to its size, add the size; at the end round up to the largest size");
    return fails ? 1 : 0;
}
