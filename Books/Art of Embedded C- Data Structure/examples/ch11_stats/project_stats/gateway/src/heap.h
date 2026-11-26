/* Chapter 9 — Heaps and Timer Wheels. Portable C17, no heap allocation (here "heap" is the data structure). */
#ifndef HEAP_H
#define HEAP_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifndef NIL8
#define NIL8 0xFFu                                     /* "no entry" for 8-bit indices */
#endif

/* the wrap-safe time comparison (§9.1.4): a is earlier than b, also across the wrap of the ms counter */
static inline bool tmr_before(uint32_t a, uint32_t b) { return (int32_t)(a - b) < 0; }

/* 9.2 a binary min-heap of software timers, ordered by deadline */
typedef struct { uint32_t deadline; uint8_t id; } tmr_t;
#define HEAP_CAP 32u
typedef struct { tmr_t a[HEAP_CAP]; uint8_t n; } theap_t;
bool   heap_push(theap_t *h, tmr_t t);                 /* false when full */
bool   heap_pop(theap_t *h, tmr_t *out);               /* removes the earliest deadline */
static inline const tmr_t *heap_peek(const theap_t *h) { return h->n ? &h->a[0] : NULL; }
void   heapify(theap_t *h);                            /* build a heap from h->a[0..n) in O(n) */
/* top-k: keep the k largest values seen, in a min-heap of size k (k <= 16) */
typedef struct { uint16_t a[16]; uint8_t n, k; } topk_t;
void   topk_add(topk_t *t, uint16_t v);

/* 9.3 the same heap with a position table: start, pop, cancel and restart a timer by its id in O(log n).
 * pos[id] = the index of timer id in a[], or NIL8 when it is not running. At most one timer per id. */
#define IHEAP_IDS 32u
typedef struct { theap_t h; uint8_t pos[IHEAP_IDS]; } iheap_t;
void   iheap_init(iheap_t *q);
bool   iheap_start(iheap_t *q, uint8_t id, uint32_t deadline);   /* start, or move if it is running */
bool   iheap_pop(iheap_t *q, tmr_t *out);
bool   iheap_cancel(iheap_t *q, uint8_t id);                      /* false: not running */
static inline const tmr_t *iheap_peek(const iheap_t *q) { return heap_peek(&q->h); }
static inline bool iheap_running(const iheap_t *q, uint8_t id) { return q->pos[id] != NIL8; }

/* 9.4 a hashed timer wheel: 8 slots, O(1) insert, one slot per tick */
#define WHEEL_SLOTS 8u
#define WHEEL_POOL 32u
typedef struct { uint16_t rounds; uint8_t id, next; } wentry_t;
typedef struct { wentry_t e[WHEEL_POOL]; uint8_t slot[WHEEL_SLOTS]; uint8_t free_head; uint32_t now; } wheel_t;
void   wheel_init(wheel_t *w);
bool   wheel_add(wheel_t *w, uint32_t delay_ticks, uint8_t id);   /* delay >= 1 */
size_t wheel_tick(wheel_t *w, uint8_t *fired, size_t cap);        /* advance 1 tick; returns ids that expired */
#endif
