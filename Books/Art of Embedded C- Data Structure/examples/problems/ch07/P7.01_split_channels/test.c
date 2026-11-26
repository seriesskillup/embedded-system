/* P7.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static node_t pool_[600];
static node_t *build(const int32_t *k, int n) { for (int i = 0; i < n; i++) { pool_[i].key = k[i]; pool_[i].next = (i + 1 < n) ? &pool_[i + 1] : NULL; } return n ? &pool_[0] : NULL; }

int main(void)
{
    static const int32_t k[] = { 1, 2, 3, 4, 5 }, want[] = { 1, 3, 5, 2, 4 };
    node_t *h = list_split_ab(build(k, 5));
    for (int i = 0; i < 5; i++) { CHECK(h != NULL && h->key == want[i]); if (h) h = h->next; }
    CHECK(h == NULL && list_split_ab(NULL) == NULL);
    for (int n = 1; n < 600; n += 7) {
        static int32_t kk[600]; for (int i = 0; i < n; i++) kk[i] = i * 3 + 1;
        h = list_split_ab(build(kk, n));
        int cnt = 0;
        for (int i = 0; i < n; i += 2) { CHECK(h && h->key == kk[i] && h == &pool_[i]); if (h) h = h->next; cnt++; }
        for (int i = 1; i < n; i += 2) { CHECK(h && h->key == kk[i] && h == &pool_[i]); if (h) h = h->next; cnt++; }
        CHECK(h == NULL && cnt == n);
    }
    return check_report("P7.01");
}
