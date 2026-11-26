/* Chapter 8 labs — check your "Your turn" functions on the PC (no board needed).
 *   cd examples/ch08_hash/lab/pc
 *   gcc -std=c17 -Wall -I../src check_your_turn.c ../src/your_turn.c ../src/hashcrc.c ../src/crc16_table.c -o check && ./check
 * Each task prints "correct" or "WRONG" with a hint. Speed is measured on the board, not here.
 */
#include <stdio.h>
#include <string.h>
#include "your_turn.h"

static void report(const char *lab, int ok, const char *hint)
{
    printf("%s: %s", lab, ok ? "correct\n" : "WRONG");
    if (!ok) printf("  (%s)\n", hint);
}

static int max_load(uint32_t lo0, uint32_t lo_step, uint32_t hi0, uint32_t hi_step)
{
    int load[32] = {0}, mx = 0;
    for (uint32_t i = 0; i < 16; i++) { uint32_t s = hash_id64_mine(lo0 + lo_step * i, hi0 + hi_step * i, 5);
        if (s >= 32u) return 99;
        if (++load[s] > mx) mx = load[s]; }
    return mx;
}

int main(void)
{
    /* Lab 8.1 */
    uint32_t h = 0; int ok = 1;
    for (uint8_t n = 0; n < 32; n++) { if (heard_mine(&h, n)) ok = 0; if (!heard_mine(&h, n)) ok = 0; }
    if (h != 0xFFFFFFFFu) ok = 0;
    h = 0; if (heard_mine(&h, 7) || h != 0x80u) ok = 0;
    report("Lab 8.1 heard_mine", ok, "false the first time, true the second; bit num set: heard_mine(&h, 7) on 0 gives 0x80");

    /* Lab 8.2 */
    ok = 1;
    for (uint32_t st = 1; st <= 256 && ok; st++) {
        if (max_load(0x2F31A000u, st, 0x5A3C0000u, 0) > 6) ok = 0;      /* a pattern in the low word */
        if (max_load(0x2F31A000u, 0, 0x5A3C0000u, st) > 6) ok = 0;      /* a pattern in the high word */
        if (max_load(0x2F31A000u, st, 0x5A3C0000u, st) > 6) ok = 0;     /* both: they must not cancel */
    }
    report("Lab 8.2 hash_id64_mine", ok, "16 IDs into 32 slots, at most 6 in one slot for patterns in lo, in hi and in both");

    /* Lab 8.3 */
    ok = 1;
    { ht_t t; ht_init(&t); uint32_t s = 9u, keys[16];
      for (int i = 0; i < 16; i++) { do keys[i] = xorshift32(&s); while (ht_insert(&t, keys[i], (uint16_t)i) != HT_OK); }
      for (int k = 0; k < 500; k++) { int i = (int)(xorshift32(&s) % 16u); ht_remove(&t, keys[i]);
          do keys[i] = xorshift32(&s); while (ht_insert(&t, keys[i], (uint16_t)i) != HT_OK); }
      ht_rebuild_mine(&t);
      int del = 0; for (unsigned i = 0; i < HT_SIZE; i++) del += t.slot[i].state == HT_DELETED;
      if (del != 0 || t.deleted != 0u || t.count != 16u) ok = 0;
      for (int i = 0; i < 16; i++) { uint16_t v; if (!ht_find(&t, keys[i], &v, NULL) || v != i) ok = 0; } }
    report("Lab 8.3 ht_rebuild_mine", ok, "after the rebuild: no tombstone, count 16, every key found with its value");

    /* Lab 8.4 */
    uint32_t seed = 3u, sum8 = 0, sum16 = 0;
    for (int r = 0; r < 4000; r++) sum8 += draws_to_repeat_mine(&seed, 8);
    for (int r = 0; r < 1000; r++) sum16 += draws_to_repeat_mine(&seed, 16);
    double a8 = sum8 / 4000.0, a16 = sum16 / 1000.0;
    report("Lab 8.4 draws_to_repeat_mine", a8 > 19.0 && a8 < 22.5 && a16 > 300.0 && a16 < 345.0,
           "about 20.7 draws for 8 bits and about 321 for 16 bits: a bitmap of the values seen, stop at the first repeat");

    return 0;
}
