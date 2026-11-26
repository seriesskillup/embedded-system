/* Chapter 5 — the weak versions of the design choices, kept to measure them. Not for use. */
#ifndef CONTRAST_H
#define CONTRAST_H
#include "rings.h"

/* §5.2 a ring with head, tail and a count changed by both sides; the hook runs between the read and the
 * write of count in the get, where an interrupt can come */
typedef struct { uint8_t buf[RB_N]; uint32_t head, tail; volatile uint32_t count; } ringc_t;
void rbc_init(ringc_t *r);
bool rbc_put(ringc_t *r, uint8_t b);
bool rbc_get(ringc_t *r, uint8_t *b, void (*irq_hook)(void));

/* §5.2 a ring with 8-bit indices and one slot kept empty (the Arduino core's design) */
typedef struct { uint8_t buf[RB_N]; volatile uint8_t head, tail; } ringi_t;
void ri_init(ringi_t *r);
bool ri_put(ringi_t *r, uint8_t b);
bool ri_get(ringi_t *r, uint8_t *b);

/* §5.3 OVERWRITE without the critical section: the hook (the interrupt's put) runs in the middle of the get */
bool ev_get_nocrit(evlog_t *l, ev_t *e, void (*irq_hook)(void));

/* §5.4 a queue with a shared count, for two threads on the PC */
typedef struct { uint8_t buf[SQ_N]; volatile uint32_t head, tail, count; } cq_t;
void cq_init(cq_t *q);
bool cq_put(cq_t *q, uint8_t b);
bool cq_get(cq_t *q, uint8_t *b);
#endif
