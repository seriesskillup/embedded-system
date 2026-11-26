/* P9.01 — sample answer. Try the problem first! */
#include "../P9.01_weakest_links/problem.h"

size_t weakest3(const pkt_t *p, size_t n, pkt_t *out)
{
    size_t k = 0;                                   /* out[0..k) is a heap: the STRONGEST kept packet at out[0] */
    for (size_t i = 0; i < n; i++) {
        if (k < 3) {                                /* not full: add, then let it climb */
            size_t j = k++; out[j] = p[i];
            while (j > 0 && out[(j - 1) / 2].rssi < out[j].rssi) { pkt_t t = out[j]; out[j] = out[(j - 1) / 2]; out[(j - 1) / 2] = t; j = (j - 1) / 2; }
        } else if (p[i].rssi < out[0].rssi) {       /* weaker than the strongest kept: replace the root, let it sink */
            out[0] = p[i];
            size_t j = 0;
            for (;;) { size_t l = 2 * j + 1, r = l + 1, m = j;
                if (l < 3 && out[l].rssi > out[m].rssi) m = l;
                if (r < 3 && out[r].rssi > out[m].rssi) m = r;
                if (m == j) break;
                pkt_t t = out[j]; out[j] = out[m]; out[m] = t; j = m; }
        }
    }
    for (size_t a = 1; a < k; a++)                  /* at most 3 items: an insertion sort, weakest first */
        for (size_t b = a; b > 0 && out[b].rssi < out[b - 1].rssi; b--) { pkt_t t = out[b]; out[b] = out[b - 1]; out[b - 1] = t; }
    return k;
}
