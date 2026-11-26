/* P9.04 — Raise the priority of a waiting message. Write your solution here (see README.md). */
#include "problem.h"

void mq_init(mq_t *q) { q->n = 0; }   /* your code */
bool mq_add(mq_t *q, uint8_t id, uint16_t prio) { (void)q; (void)id; (void)prio; return false; }
bool mq_raise(mq_t *q, uint8_t id, uint16_t prio) { (void)q; (void)id; (void)prio; return false; }
bool mq_pop(mq_t *q, uint8_t *id) { (void)q; *id = 0; return false; }
