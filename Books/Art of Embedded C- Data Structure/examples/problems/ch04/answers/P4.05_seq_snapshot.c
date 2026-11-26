/* P4.05 — sample answer. Try the problem first! */
#include "../P4.05_seq_snapshot/problem.h"

uint32_t snap_read(const snap_t *r, reading_t *out)
{
    uint32_t again = 0;
    for (;;) {
        uint32_t g1 = rd(&r->gen);
        out->seq = rd(&r->seq);
        out->moisture = rd(&r->moisture);
        out->battery_mv = rd(&r->battery_mv);
        if ((g1 & 1u) == 0u && rd(&r->gen) == g1) return again;  /* no write began or ended meanwhile */
        again++;
    }
}
