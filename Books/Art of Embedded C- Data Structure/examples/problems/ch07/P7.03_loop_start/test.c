/* P7.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static node_t pool_[600];
static node_t *build(const int32_t *k, int n) { for (int i = 0; i < n; i++) { pool_[i].key = k[i]; pool_[i].next = (i + 1 < n) ? &pool_[i + 1] : NULL; } return n ? &pool_[0] : NULL; }

int main(void)
{
    static const int32_t k[] = { 1, 2, 3, 4, 5 };
    node_t *h = build(k, 5); pool_[4].next = &pool_[2];
    CHECK(loop_start(h) == &pool_[2]);
    CHECK(loop_start(build(k, 5)) == NULL && loop_start(NULL) == NULL);
    static int32_t kk[500];
    for (int n = 1; n < 500; n += 3) {
        for (int i = 0; i < n; i++) kk[i] = 7;                     /* equal keys: compare nodes */
        for (int s = 0; s < n; s += 5) {
            h = build(kk, n); pool_[n - 1].next = &pool_[s];
            CHECK(loop_start(h) == &pool_[s]);
        }
        CHECK(loop_start(build(kk, n)) == NULL);
    }
    return check_report("P7.03");
}
