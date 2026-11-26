/* P11.01 — sample answer. Try the problem first! */
#include "../P11.01_moisture_range/problem.h"

static void add(mr_t *m, uint8_t bin, int32_t d)
{
    for (uint32_t j = (uint32_t)bin + 1u; j <= MR_BINS; j += j & (0u - j)) m->t[j] = (uint32_t)((int32_t)m->t[j] + d);
}

static uint32_t prefix(const mr_t *m, uint8_t i)              /* nodes in bins [0, i) */
{
    uint32_t s = 0;
    for (uint32_t j = i; j > 0u; j &= j - 1u) s += m->t[j];
    return s;
}

void mr_init(mr_t *m)
{
    for (uint32_t j = 0; j <= MR_BINS; j++) m->t[j] = 0;
    for (uint32_t n = 0; n < MR_NODES; n++) m->bin[n] = 0xFFu;
}

void mr_set(mr_t *m, uint8_t node, uint8_t bin)
{
    if (m->bin[node] != 0xFFu) add(m, m->bin[node], -1);     /* out of the old bin ... */
    add(m, bin, +1);                                          /* ... into the new one */
    m->bin[node] = bin;
}

void mr_forget(mr_t *m, uint8_t node)
{
    if (m->bin[node] == 0xFFu) return;
    add(m, m->bin[node], -1);
    m->bin[node] = 0xFFu;
}

uint32_t mr_count(const mr_t *m, uint8_t a, uint8_t b) { return prefix(m, b) - prefix(m, a); }
