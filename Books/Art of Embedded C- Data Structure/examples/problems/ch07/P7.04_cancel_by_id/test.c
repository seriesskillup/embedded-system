/* P7.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    static valve_timer_t t[40]; link_t head;
    for (int trial = 0; trial < 2000; trial++) {
        int n = trial % 40;
        head.next = NULL;
        for (int i = n - 1; i >= 0; i--) { t[i].id = (uint8_t)((i * 7 + trial) % 50); t[i].deadline = (uint32_t)i; t[i].link.next = head.next; head.next = &t[i].link; }
        uint8_t id = (uint8_t)(trial % 50);
        int want = -1; for (int i = 0; i < n; i++) if (t[i].id == id) { want = i; break; }
        valve_timer_t *got = cancel_by_id(&head, id);
        CHECK(want < 0 ? got == NULL : got == &t[want]);
        int k = 0;
        for (link_t *l = head.next; l != NULL; l = l->next, k++) {
            if (k == want) k++;
            CHECK(k < n && l == &t[k].link);
            if (k >= n) break;
        }
    }
    head.next = NULL; CHECK(cancel_by_id(&head, 1) == NULL);
    return check_report("P7.04");
}
