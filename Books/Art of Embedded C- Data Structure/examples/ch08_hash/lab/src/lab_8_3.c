/* Lab 8.3 (§8.4) — the node table of 32 slots: fill it to 8, 16 and 24 random IDs; count the inserts that fail;
 * time a lookup of a stored ID and of an unknown ID (average and largest of all stored IDs).
 * Then 2 000 nodes leave and join (remove one, insert a new one): the tombstones make the unknown lookup slower.
 * Your rebuild removes them.
 */
#include <AecBench.h>
#include "hashcrc.h"
#include "your_turn.h"

static ht_t t;
static uint32_t ids[32];
static uint32_t seed = 2026u;
static uint32_t rnd32(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }

static void time_lookups(int n)
{
    uint32_t sum = 0, mx = 0, usum = 0, umx = 0;
    for (int i = 0; i < n; i++) {
        uint32_t mn, m; uint16_t v;
        AEC_MEASURE(mn, m, g_sink = ht_find(&t, ids[i], &v, NULL));
        sum += mn; if (mn > mx) mx = mn;
        uint32_t unknown = rnd32();
        AEC_MEASURE(mn, m, g_sink = ht_find(&t, unknown, &v, NULL));
        usum += mn; if (mn > umx) umx = mn;
    }
    bench_print("  stored ID: average "); bench_print_u32(sum / (uint32_t)n); bench_print(", largest "); bench_print_u32(mx);
    bench_print(" | unknown ID: average "); bench_print_u32(usum / (uint32_t)n); bench_print(", largest "); bench_print_u32(umx);
    bench_println(" cycles");
}

static int fill(int n)
{
    int failed = 0, k = 0;
    ht_init(&t);
    while (k < n) { uint32_t id = rnd32(); ht_status s = ht_insert(&t, id, (uint16_t)k); if (s == HT_OK) ids[k++] = id; else if (s == HT_FULL_PROBE) failed++; }
    return failed;
}

void lab_8_3(void)
{
    bench_println("Lab 8.3: the node table, 32 slots, at most 8 probes");
    const int loads[3] = { 8, 16, 24 };
    for (int j = 0; j < 3; j++) {
        int failed = fill(loads[j]);
        bench_print_u32((uint32_t)loads[j]); bench_print(" IDs: inserts that failed: "); bench_print_u32((uint32_t)failed); bench_println("");
        time_lookups(loads[j]);
    }
    (void)fill(16);
    for (int k = 0; k < 2000; k++) {                         /* nodes leave and join: tombstones grow */
        int i = (int)(rnd32() % 16u);
        (void)ht_remove(&t, ids[i]);
        uint32_t id; do id = rnd32(); while (ht_insert(&t, id, (uint16_t)i) != HT_OK);
        ids[i] = id;
    }
    bench_print("after 2 000 leave/join: tombstones "); bench_print_u32(t.deleted); bench_println("");
    time_lookups(16);
    ht_rebuild_mine(&t);
    bench_print("after your rebuild: tombstones "); bench_print_u32(t.deleted); bench_println("");
    time_lookups(16);
}
