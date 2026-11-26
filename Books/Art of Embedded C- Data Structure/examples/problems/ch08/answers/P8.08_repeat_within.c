/* P8.08 — sample answer. Try the problem first! */
#include "../P8.08_repeat_within/problem.h"

#define SL 64u
enum { E = 0, U = 1, D = 2 };
static uint32_t key[SL]; static uint8_t st[SL];
static uint32_t home(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x >> 26; }

static bool has(uint32_t v)
{
    for (uint32_t s = home(v), p = 0; p < SL && st[s] != E; p++, s = (s + 1u) & (SL - 1u)) if (st[s] == U && key[s] == v) return true;
    return false;
}
static void put(uint32_t v)
{
    uint32_t s = home(v);
    while (st[s] == U) s = (s + 1u) & (SL - 1u);                     /* at most 32 used of 64: a free slot exists */
    key[s] = v; st[s] = U;
}
static void del(uint32_t v)
{
    for (uint32_t s = home(v), p = 0; p < SL && st[s] != E; p++, s = (s + 1u) & (SL - 1u))
        if (st[s] == U && key[s] == v) { st[s] = D; return; }        /* a tombstone */
}

bool repeat_within(const uint32_t *id, size_t n, size_t k)
{
    for (uint32_t s = 0; s < SL; s++) st[s] = E;
    if (k == 0u) return false;
    for (size_t i = 0; i < n; i++) {
        if (has(id[i])) return true;
        put(id[i]);
        if (i >= k) del(id[i - k]);                                  /* it leaves the window */
        if (i % 64u == 63u) {                                         /* rebuild now and then: drop the tombstones */
            for (uint32_t s = 0; s < SL; s++) st[s] = E;
            for (size_t q = (i + 1 > k ? i + 1 - k : 0); q <= i; q++) put(id[q]);
        }
    }
    return false;
}
