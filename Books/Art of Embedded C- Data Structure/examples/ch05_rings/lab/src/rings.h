/* Chapter 5 — Ring Buffers and Queues. Portable C17, no heap.
 * §5.1.3 counters that wrap: a power-of-2 slot, the wrap-safe "earlier than";
 * §5.2 a byte ring between one interrupt and the main loop (free-running counters, a compiler barrier);
 * §5.3 a ring of records with a full policy: drop the new one, or overwrite the oldest (a short critical section);
 * §5.4 the same ring with C11 release and acquire, for any core; a batch with one publish;
 * §5.5 ping-pong: two halves, one owner each, an overrun counter. */
#ifndef RINGS_H
#define RINGS_H
#ifndef __cplusplus
#include <stdatomic.h>                                    /* C only: a sketch (C++) may include this header for the types */
#define RINGS_ASSERT _Static_assert
#else
#define RINGS_ASSERT static_assert
#endif
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* §5.1.3 time that wraps: a is earlier than b, also across the 2^32 wrap (for differences below 2^31) */
static inline bool time_before(uint32_t a, uint32_t b) { return (int32_t)(a - b) < 0; }

/* A short critical section: on the target, save PRIMASK and disable interrupts; on the host, nothing.
 * A sketch defines RINGS_TARGET (the lab and the project do it in rings_cfg.h). */
#if defined(__has_include)
#if __has_include("rings_cfg.h")
#include "rings_cfg.h"
#endif
#endif
#ifndef CRIT_ENTER
#define CRIT_ENTER() do { } while (0)
#define CRIT_EXIT()  do { } while (0)
#endif

/* §5.2 a single-producer single-consumer ring of bytes */
#define RB_N 64u                                          /* a power of 2 */
RINGS_ASSERT((RB_N & (RB_N - 1u)) == 0u, "RB_N must be a power of 2");
typedef struct {
    uint8_t buf[RB_N];
    volatile uint32_t wr;                                 /* written only by the producer */
    volatile uint32_t rd;                                 /* written only by the consumer */
} ring_t;
void rb_init(ring_t *r);
bool rb_put(ring_t *r, uint8_t b);                        /* producer: false when full (the byte is dropped) */
bool rb_get(ring_t *r, uint8_t *b);                       /* consumer: false when empty */
static inline uint32_t rb_count(const ring_t *r) { return r->wr - r->rd; }

/* §5.3 a ring of records: the gateway's event log */
#define EV_N 16u                                          /* a power of 2 */
RINGS_ASSERT((EV_N & (EV_N - 1u)) == 0u, "EV_N must be a power of 2");
typedef struct { uint32_t t_ms; uint8_t code; uint8_t node; uint16_t arg; } ev_t;   /* 8 bytes */
typedef enum { EV_DROP_NEW, EV_OVERWRITE } ev_policy_t;
typedef struct {
    ev_t buf[EV_N];
    volatile uint32_t wr, rd;
    uint32_t lost;                                        /* records dropped (DROP_NEW) or overwritten (OVERWRITE) */
    ev_policy_t policy;
} evlog_t;
void ev_init(evlog_t *l, ev_policy_t policy);
bool ev_put(evlog_t *l, const ev_t *e);                   /* false only with DROP_NEW and a full ring */
bool ev_get(evlog_t *l, ev_t *e);                         /* the oldest record; false when empty */
size_t ev_newest(const evlog_t *l, size_t k, ev_t *out);  /* copy the newest k (or fewer), oldest first; nothing removed */
static inline uint32_t ev_count(const evlog_t *l) { return l->wr - l->rd; }

#ifndef __cplusplus
/* §5.4 the ring with C11 atomics: right on any core, with any compiler optimisation */
#define SQ_N 64u
RINGS_ASSERT((SQ_N & (SQ_N - 1u)) == 0u, "SQ_N must be a power of 2");
typedef struct {
    uint8_t buf[SQ_N];
    _Atomic uint32_t wr;                                  /* written only by the producer */
    _Atomic uint32_t rd;                                  /* written only by the consumer */
} spsc_t;
void     sq_init(spsc_t *q);
bool     sq_put(spsc_t *q, uint8_t b);
bool     sq_get(spsc_t *q, uint8_t *b);
uint32_t sq_put_block(spsc_t *q, const uint8_t *src, uint32_t n);   /* as many as fit; ONE release store */
uint32_t sq_get_block(spsc_t *q, uint8_t *dst, uint32_t n);         /* as many as wait; ONE release store */
#endif

/* §5.5 ping-pong: the DMA fills one half while the CPU uses the other */
typedef struct {
    uint8_t *buf;                                         /* 2 x half bytes */
    uint16_t half;
    volatile uint8_t ready_mask;                          /* bit h: half h is full and not yet released */
    volatile uint32_t overruns;                           /* the DMA started on a half still in use */
    uint8_t next;                                         /* the half the CPU takes next: 0, 1, 0, ... */
} pingpong_t;
void pp_init(pingpong_t *p, uint8_t *buf, uint16_t half);
void pp_dma_half_done(pingpong_t *p, uint8_t half);       /* the DMA interrupt */
bool pp_take(pingpong_t *p, const uint8_t **data, uint8_t *half);   /* main loop: the next full half */
void pp_release(pingpong_t *p, uint8_t half);             /* main loop: in a critical section */
#ifdef __cplusplus
}
#endif
#endif
