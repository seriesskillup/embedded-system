/* P9.03 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static void make(iheap_t *q, uint32_t *s)
{
    *s = *s * 1664525u + 1013904223u; q->n = (uint8_t)((*s >> 16) % 33u); for (uint32_t i = 0; i < IDS; i++) q->pos[i] = NIL8;
    uint8_t ids[IDS]; for (uint8_t i = 0; i < IDS; i++) ids[i] = i;
    for (uint8_t i = 0; i < q->n; i++) { *s = *s * 1664525u + 1013904223u; uint8_t j = (uint8_t)(i + (*s >> 8) % (IDS - i)); uint8_t t = ids[i]; ids[i] = ids[j]; ids[j] = t; }
    uint32_t base = *s;
    for (uint8_t i = 0; i < q->n; i++) {             /* a heap built by climbing, positions kept right */
        *s = *s * 1664525u + 1013904223u; q->a[i] = (tmr_t){ base + (*s >> 12), ids[i] }; uint8_t k = i;
        while (k > 0 && (int32_t)(q->a[k].deadline - q->a[(k - 1) / 2].deadline) < 0) { tmr_t t = q->a[k]; q->a[k] = q->a[(k - 1) / 2]; q->a[(k - 1) / 2] = t; k = (uint8_t)((k - 1) / 2); }
    }
    for (uint8_t i = 0; i < q->n; i++) q->pos[q->a[i].id] = i;
}

int main(void)
{
    iheap_t q = { .n = 3 }; for (uint32_t i = 0; i < IDS; i++) q.pos[i] = NIL8;
    q.a[0] = (tmr_t){ 5, 4 }; q.a[1] = (tmr_t){ 9, 0 }; q.a[2] = (tmr_t){ 12, 7 }; q.pos[4] = 0; q.pos[0] = 1; q.pos[7] = 2;
    CHECK(iheap_valid(&q));
    q.pos[0] = 2; CHECK(!iheap_valid(&q)); q.pos[0] = 1;
    q.pos[9] = 1; CHECK(!iheap_valid(&q)); q.pos[9] = NIL8;           /* id 9 is not in the array */
    q.a[1].deadline = 4; CHECK(!iheap_valid(&q)); q.a[1].deadline = 9;
    q.a[2].id = 4; q.pos[7] = NIL8; CHECK(!iheap_valid(&q));           /* id 4 twice */
    iheap_t e = { .n = 0 }; for (uint32_t i = 0; i < IDS; i++) e.pos[i] = NIL8; CHECK(iheap_valid(&e));
    q = (iheap_t){ .n = 2 }; for (uint32_t i = 0; i < IDS; i++) q.pos[i] = NIL8;      /* across the wrap: valid */
    q.a[0] = (tmr_t){ 0xFFFFFFF0u, 1 }; q.a[1] = (tmr_t){ 0x10u, 2 }; q.pos[1] = 0; q.pos[2] = 1; CHECK(iheap_valid(&q));
    uint32_t s = 5u;
    for (int t = 0; t < 3000; t++) {
        make(&q, &s); CHECK(iheap_valid(&q));
        if (q.n >= 2) { iheap_t b = q; s = s * 1664525u + 1013904223u;
            switch (s >> 30) {
            case 0: { uint8_t i = (uint8_t)(1u + (s >> 8) % (b.n - 1u)); b.a[i].deadline = b.a[(i - 1) / 2].deadline - 1u; break; }   /* order */
            case 1: { uint8_t i = (uint8_t)((s >> 8) % b.n), j = (uint8_t)((i + 1u) % b.n); b.pos[b.a[i].id] = j; break; }               /* pos */
            case 2: if (b.n < IDS) { uint8_t id = 0; while (b.pos[id] != NIL8) id++; b.pos[id] = (uint8_t)((s >> 8) % b.n); }   /* a ghost */
                    else b.pos[b.a[0].id] = NIL8;                                                                                    /* all ids used: lose one */
                    break;
            default: { uint8_t i = (uint8_t)((s >> 8) % b.n); b.pos[b.a[i].id] = NIL8; break; }                                         /* lost */
            }
            CHECK(!iheap_valid(&b)); }
    }
    return check_report("P9.03");
}
