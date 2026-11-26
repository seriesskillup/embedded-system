/* P9.04 — Raise the priority of a waiting message (§9.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define MQ_CAP 16u
#define NIL8 0xFFu
typedef struct { uint8_t id[MQ_CAP]; uint16_t prio[MQ_CAP]; uint8_t n; uint8_t pos[MQ_CAP]; } mq_t;   /* ids 0..15 */
void mq_init(mq_t *q);
bool mq_add(mq_t *q, uint8_t id, uint16_t prio);
bool mq_raise(mq_t *q, uint8_t id, uint16_t prio);
bool mq_pop(mq_t *q, uint8_t *id);
#endif
