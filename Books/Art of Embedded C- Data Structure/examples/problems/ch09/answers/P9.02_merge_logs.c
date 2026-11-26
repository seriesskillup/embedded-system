/* P9.02 — sample answer. Try the problem first! */
#include "../P9.02_merge_logs/problem.h"

typedef struct { uint32_t t; uint8_t log; } head_t;   /* the next record of one log */

static bool earlier(head_t a, head_t b)                /* wrap-safe; equal times: the lower log first */
{
    int32_t d = (int32_t)(a.t - b.t);
    return d < 0 || (d == 0 && a.log < b.log);
}

size_t merge_logs(const rec_t *const *logs, const size_t *len, size_t k, rec_t *out)
{
    head_t h[16]; size_t n = 0, pos[16] = {0}, w = 0;
    for (size_t i = 0; i < k; i++) {
        if (len[i] == 0) continue;
        size_t j = n++; h[j] = (head_t){ logs[i][0].t, (uint8_t)i };
        while (j > 0 && earlier(h[j], h[(j - 1) / 2])) { head_t x = h[j]; h[j] = h[(j - 1) / 2]; h[(j - 1) / 2] = x; j = (j - 1) / 2; }
    }
    while (n > 0) {
        uint8_t g = h[0].log;
        out[w++] = logs[g][pos[g]++];                   /* the earliest record of all */
        if (pos[g] < len[g]) h[0] = (head_t){ logs[g][pos[g]].t, g };   /* the next of the same log replaces it */
        else h[0] = h[--n];                             /* that log is empty: the last head fills the hole */
        size_t j = 0;                                   /* let it sink */
        for (;;) { size_t l = 2 * j + 1, r = l + 1, m = j;
            if (l < n && earlier(h[l], h[m])) m = l;
            if (r < n && earlier(h[r], h[m])) m = r;
            if (m == j) break;
            head_t x = h[j]; h[j] = h[m]; h[m] = x; j = m; }
    }
    return w;
}
