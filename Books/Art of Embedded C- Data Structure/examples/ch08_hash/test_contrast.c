/* Chapter 8 — shows where each weak version fails, with the numbers of the book.
 * gcc -std=c17 -O2 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c hashcrc.c crc16_table.c -lm -o tc && ./tc
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contrast.h"

static uint32_t rng = 12345u;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }   /* xorshift32 */

#define BATCH 0x2F31A000u          /* the node IDs of one production batch: BATCH + 16 * i */

int main(void)
{
    /* 1. bucket load: 16 node IDs BATCH + stride * i into 32 slots (§8.3, Figure 8.4) */
    const char *nm[4] = { "low bits (& 0x1F)", "one multiplication", "mix32", "% 31 (division)" };
    for (int hsel = 0; hsel < 4; hsel++) {
        int used16 = 0, max16 = 0, worst = 0, wstride = 0;
        for (uint32_t stride = 1; stride <= 512; stride++) {
            int load[32] = {0}, mx = 0, used = 0;
            for (uint32_t i = 0; i < 16; i++) {
                uint32_t id = BATCH + stride * i;
                uint32_t h = hsel == 0 ? hash_mask(id, 5) : hsel == 1 ? hash_mul32(id, 5) : hsel == 2 ? hash_mix32(id, 5) : hash_mod(id, 31);
                load[h]++;
            }
            for (int b = 0; b < 32; b++) { if (load[b] > mx) mx = load[b]; if (load[b]) used++; }
            if (stride == 16) {
                used16 = used; max16 = mx;
                printf("  stride 16, %-18s slots:", nm[hsel]);
                for (uint32_t i = 0; i < 16; i++) { uint32_t id = BATCH + 16u * i;
                    printf(" %u", hsel == 0 ? hash_mask(id, 5) : hsel == 1 ? hash_mul32(id, 5) : hsel == 2 ? hash_mix32(id, 5) : hash_mod(id, 31)); }
                printf("\n");
            }
            if (mx > worst) { worst = mx; wstride = (int)stride; }
        }
        printf("16 IDs into 32 slots, %-18s stride 16: %2d slots used, max load %d; worst over strides 1..512: max load %2d (stride %d)\n",
               nm[hsel], used16, max16, worst, wstride);
        if (hsel == 0) assert(used16 == 2 && max16 == 8);
    }
    printf("trace: 0x2F31A040 & 31 = %u, mul32 = %u, mix32 = %u\n", hash_mask(0x2F31A040u, 5), hash_mul32(0x2F31A040u, 5), hash_mix32(0x2F31A040u, 5));

    /* 2. linear list vs node table: 16 nodes (load 0.5) */
    reg_entry_t reg[16]; ht_t t; ht_init(&t);
    for (uint32_t i = 0; i < 16; i++) { reg[i].key = BATCH + 16u * i; reg[i].value = (uint16_t)i; assert(ht_insert(&t, reg[i].key, (uint16_t)i) == HT_OK); }
    uint32_t cmps = 0, probes_sum = 0; uint8_t pmax = 0;
    for (uint32_t i = 0; i < 16; i++) { uint16_t v; uint8_t p; assert(reg_find_linear(reg, 16, reg[i].key, &v, &cmps) && v == i);
        assert(ht_find(&t, reg[i].key, &v, &p) && v == i); probes_sum += p; if (p > pmax) pmax = p; }
    uint32_t miss_cmps = 0, mp_sum = 0, mp_max = 0; uint16_t dummy;
    for (uint32_t q = 0; q < 1000; q++) { uint8_t pm; uint32_t k = 0x7A000000u + rnd() % 0x01000000u;   /* nodes of another gateway */
        (void)reg_find_linear(reg, 16, k, &dummy, &miss_cmps); (void)ht_find(&t, k, &dummy, &pm); mp_sum += pm; if (pm > mp_max) mp_max = pm; }
    printf("16 nodes: list average %.1f compares (unknown ID: %.0f); table average %.2f probes, max %u (unknown ID: average %.2f, max %u)\n",
           cmps / 16.0, miss_cmps / 1000.0, probes_sum / 16.0, pmax, mp_sum / 1000.0, mp_max);

    /* 3. the trace of §8.4: three IDs, two with the same home slot */
    for (uint32_t i = 0; i < 64; i++) printf("%s0x%08X:%u", i % 8 ? " " : "\n  ", BATCH + 16u * i, hash_mix32(BATCH + 16u * i, 5));
    printf("\n");

    /* 4. removing without a tombstone breaks a probe chain */
    uint32_t a = 0, b = 0;
    for (uint32_t i = 0; i < 64 && !b; i++) for (uint32_t j = i + 1; j < 64; j++)
        if (hash_mix32(BATCH + 16u * i, 5) == hash_mix32(BATCH + 16u * j, 5)) { a = BATCH + 16u * i; b = BATCH + 16u * j; break; }
    ht_t u; ht_init(&u); assert(ht_insert(&u, a, 1) == HT_OK && ht_insert(&u, b, 2) == HT_OK);
    ht_remove_no_tombstone(&u, a);
    uint16_t v; bool found_bad = ht_find(&u, b, &v, NULL);
    ht_t w; ht_init(&w); (void)ht_insert(&w, a, 1); (void)ht_insert(&w, b, 2); (void)ht_remove(&w, a);
    bool found_ok = ht_find(&w, b, &v, NULL);
    printf("IDs 0x%08X and 0x%08X share home slot %u; remove the first: no tombstone -> find %s; tombstone -> %s\n",
           a, b, hash_mix32(a, 5), found_bad ? "found" : "NOT found", found_ok ? "found" : "not found");
    assert(!found_bad && found_ok);

    /* 5. probes vs load factor (32 slots, random keys, no probe bound), 20 000 tables per load */
    const int fills[4] = { 8, 16, 24, 29 };
    for (int f = 0; f < 4; f++) {
        double succ = 0, unsucc = 0; int maxp = 0; long long nsucc = 0, nun = 0, over = 0;
        for (int trial = 0; trial < 20000; trial++) {
            uint8_t used[32] = {0};
            for (int i = 0; i < fills[f]; i++) {
                uint32_t h = hash_mix32(rnd(), 5), d = 0;
                while (used[h]) { h = (h + 1) & 0x1Fu; d++; }
                used[h] = 1;
                succ += d + 1; nsucc++; if ((int)d + 1 > maxp) maxp = (int)d + 1; if (d + 1 > HT_MAX_PROBE) over++;
            }
            for (int q = 0; q < 8; q++) { uint32_t h = hash_mix32(rnd(), 5), d = 1; while (used[h]) { h = (h + 1) & 0x1Fu; d++; } unsucc += d; nun++; }
        }
        printf("load %.2f (%2d keys): found %.2f probes, not found %.2f, max %d, inserts beyond %u probes %.2f%%\n",
               fills[f] / 32.0, fills[f], succ / nsucc, unsucc / nun, maxp, HT_MAX_PROBE, 100.0 * over / nsucc);
    }

    /* 6. error detection: the 15 bytes of a DATA packet before its CRC, 200 000 trials per error type */
    const char *names[5] = { "1 bit", "2 bits", "swap 2 bytes", "burst <= 16 bits", "1-4 random bytes" };
    enum { N = 15 };
    for (int e = 0; e < 5; e++) {
        long miss_sum = 0, miss_fl = 0, miss_crc = 0, trials = 200000;
        for (long tr = 0; tr < trials; tr++) {
            uint8_t m[N], c[N];
            for (int i = 0; i < N; i++) m[i] = (uint8_t)rnd();
            memcpy(c, m, N);
            if (e == 0) { uint32_t bit = rnd() % (N * 8); c[bit / 8] ^= (uint8_t)(1u << (bit % 8)); }
            else if (e == 1) { uint32_t b1 = rnd() % (N * 8), b2; do b2 = rnd() % (N * 8); while (b2 == b1);
                               c[b1 / 8] ^= (uint8_t)(1u << (b1 % 8)); c[b2 / 8] ^= (uint8_t)(1u << (b2 % 8)); }
            else if (e == 2) { uint32_t i = rnd() % N, j; do j = rnd() % N; while (j == i || m[i] == m[j]); uint8_t x = c[i]; c[i] = c[j]; c[j] = x; }
            else if (e == 3) { uint32_t len = 2 + rnd() % 15, start = rnd() % (N * 8 - len + 1); c[start / 8] ^= (uint8_t)(1u << (start % 8));
                               uint32_t end = start + len - 1; c[end / 8] ^= (uint8_t)(1u << (end % 8));
                               for (uint32_t bpos = start + 1; bpos < end; bpos++) if (rnd() & 1u) c[bpos / 8] ^= (uint8_t)(1u << (bpos % 8)); }
            else { int k = 1 + (int)(rnd() % 4); for (int q = 0; q < k; q++) { uint32_t i = rnd() % N; uint8_t nv; do nv = (uint8_t)rnd(); while (nv == c[i]); c[i] = nv; } }
            if (memcmp(m, c, N) == 0) { tr--; continue; }
            if (sum8(m, N) == sum8(c, N)) miss_sum++;
            if (fletcher16(m, N) == fletcher16(c, N)) miss_fl++;
            if (crc16_ccitt_table(crc16_table, m, N) == crc16_ccitt_table(crc16_table, c, N)) miss_crc++;
        }
        printf("%-17s undetected of 200000: sum8 %ld, fletcher16 %ld, crc16 %ld\n", names[e], miss_sum, miss_fl, miss_crc);
        if (e <= 1 || e == 3) assert(miss_crc == 0);
    }

    /* 7. the birthday numbers (§8.5) */
    const int ns[7] = { 23, 50, 100, 200, 300, 500, 16 }; const double ms[7] = { 365, 65536, 65536, 65536, 65536, 65536, 256 };
    for (int i = 0; i < 7; i++) { double p = 1; for (int k = 0; k < ns[i]; k++) p *= (ms[i] - k) / ms[i];
        printf("birthday: %3d keys, %5.0f values: exact %.3f, approximation %.3f\n", ns[i], ms[i], 1 - p, 1 - exp(-(double)ns[i] * (ns[i] - 1) / (2 * ms[i]))); }
    puts("ch08 contrast tests: all passed");
    return 0;
}
