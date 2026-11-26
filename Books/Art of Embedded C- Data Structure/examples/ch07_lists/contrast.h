/* Chapter 7 — the weak versions from the design-choice boxes. For tests and labs only. */
#ifndef CH07_CONTRAST_H
#define CH07_CONTRAST_H
#include "lists.h"
node_t  *list_reverse_nosave(node_t *head);                        /* §7.2: rewire before save */

/* §7.2 a sorted array of deadlines: insert and cancel, counting element moves */
typedef struct { uint32_t d[64]; uint16_t n; } tarr_t;
void     tarr_insert(tarr_t *t, uint32_t deadline, uint32_t *moves);
bool     tarr_cancel(tarr_t *t, uint32_t deadline, uint32_t *moves);

void     pool_free_nocheck(pool_t *p, void *blk);                   /* §7.4: no double-free check */
#endif
