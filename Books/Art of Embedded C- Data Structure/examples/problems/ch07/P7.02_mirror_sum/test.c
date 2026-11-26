/* P7.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static node_t pool_[600];
static node_t *build(const int32_t *k, int n) { for (int i = 0; i < n; i++) { pool_[i].key = k[i]; pool_[i].next = (i + 1 < n) ? &pool_[i + 1] : NULL; } return n ? &pool_[0] : NULL; }

int main(void)
{
    static const int32_t a[] = { 5, 4, 2, 1 }, b[] = { 4, 2, 2, 3 };
    CHECK(mirror_max(build(a, 4)) == 6);
    CHECK(mirror_max(build(b, 4)) == 7);
    uint32_t r = 4u; static int32_t k[600];
    for (int n = 2; n <= 600; n += 2) {
        for (int i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; k[i] = (int32_t)((r >> 12) % 20000u) - 10000; }
        node_t *h = build(k, n);
        int32_t want = INT32_MIN; for (int i = 0; i < n / 2; i++) if (k[i] + k[n - 1 - i] > want) want = k[i] + k[n - 1 - i];
        CHECK(mirror_max(h) == want);
        node_t *p = h; for (int i = 0; i < n; i++) { CHECK(p == &pool_[i]); if (p) p = p->next; } CHECK(p == NULL);   /* restored */
    }
    return check_report("P7.02");
}
