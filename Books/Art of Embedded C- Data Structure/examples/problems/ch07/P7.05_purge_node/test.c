/* P7.05 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static void push(fifo_t *q, qpkt_t *p) { p->link.next = NULL; q->tail->next = &p->link; q->tail = &p->link; q->n++; }

int main(void)
{
    static qpkt_t pk[64]; qpkt_t *fr[64]; fifo_t q;
    const uint32_t A = 0x2F31A040u, B = 0x2F31A050u, C = 0x2F31A060u;
    const uint32_t ex[5] = { A, B, A, C, A };
    q.head.next = NULL; q.tail = &q.head; q.n = 0;
    for (int i = 0; i < 5; i++) { pk[i].node_id = ex[i]; pk[i].seq = (uint16_t)i; push(&q, &pk[i]); }
    CHECK(purge_node(&q, A, fr, 64) == 3 && q.n == 2);
    CHECK(q.head.next == &pk[1].link && pk[1].link.next == &pk[3].link && pk[3].link.next == NULL && q.tail == &pk[3].link);
    CHECK(fr[0] == &pk[0] && fr[1] == &pk[2] && fr[2] == &pk[4]);
    push(&q, &pk[5]); pk[5].node_id = A; CHECK(q.tail == &pk[5].link);
    CHECK(purge_node(&q, B, fr, 64) == 1 && purge_node(&q, C, fr, 64) == 1 && q.head.next == &pk[5].link && q.tail == &pk[5].link);
    CHECK(purge_node(&q, A, fr, 64) == 1 && q.n == 0 && q.head.next == NULL && q.tail == &q.head);
    CHECK(purge_node(&q, A, fr, 64) == 0);
    uint32_t r = 3u;
    for (int trial = 0; trial < 3000; trial++) {
        q.head.next = NULL; q.tail = &q.head; q.n = 0;
        r = r * 1664525u + 1013904223u; int n = (int)((r >> 8) % 40u);
        uint32_t ids[64];
        for (int i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; ids[i] = 0x2F31A000u + 16u * ((r >> 20) % 4u); pk[i].node_id = ids[i]; pk[i].seq = (uint16_t)i; push(&q, &pk[i]); }
        uint32_t kill = 0x2F31A000u + 16u * ((r >> 4) % 4u); size_t want = 0; for (int i = 0; i < n; i++) if (ids[i] == kill) want++;
        size_t cap = (trial % 5 == 0) ? 64u : 64u;
        size_t got = purge_node(&q, kill, fr, cap);
        CHECK(got == want && q.n == (uint16_t)(n - (int)want));
        int k = 0; link_t *last = &q.head; bool ok = true;
        for (link_t *l = q.head.next; l; l = l->next) { qpkt_t *p = CONTAINER_OF(l, qpkt_t, link); while (k < n && ids[k] == kill) k++; if (p != &pk[k] || p->node_id == kill) ok = false; k++; last = l; }
        CHECK(ok && q.tail == last);
        bool order = true; for (size_t i = 1; i < got; i++) if (fr[i]->seq <= fr[i - 1]->seq) order = false; CHECK(order);
    }
    return check_report("P7.05");
}
