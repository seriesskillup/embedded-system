/* Chapter 4 — data shared with an interrupt.
 *   §4.2 cnt_t      a counter with one writer (the interrupt); the main loop takes differences
 *   §4.3 ms64_t     a 64-bit time in two words; the reader reads hi, lo, hi again
 *   §4.4 rxstat_t   a record of four counters; the main loop copies it in a critical section
 *   §4.5 mail_t     one packet handed over with a flag; a compiler barrier orders the data and the flag
 * The functions named *_isr run in the interrupt; all others run in the main loop. Host-test and target. */
#ifndef SHARED_H
#define SHARED_H
#include <stdbool.h>
#include <stdint.h>
#include "shared_cfg.h"
#ifdef __cplusplus
extern "C" {
#endif

/* §4.2 — one writer per variable */
typedef struct { volatile uint32_t n; } cnt_t;                  /* written only by the interrupt */
static inline void cnt_isr_add(cnt_t *c, uint32_t k) { c->n += k; }
uint32_t cnt_since(const cnt_t *c, uint32_t *last);             /* main loop: the count since the last call */

/* §4.3 — a value wider than one store */
typedef struct { volatile uint32_t lo, hi; } ms64_t;            /* written only by the tick interrupt */
void     ms64_isr_tick(ms64_t *t);                              /* + 1 ms */
uint64_t ms64_read(const ms64_t *t);                            /* main loop: hi, lo, hi again */

/* §4.4 — a record: a consistent copy in a critical section */
typedef struct { uint32_t packets, bytes, crc_err, last_ms; } rxstat_t;
void rxstat_isr_packet(rxstat_t *s, uint32_t len, bool crc_ok, uint32_t now_ms);
void rxstat_copy(const rxstat_t *s, rxstat_t *out);            /* main loop: copy all four fields at once */

/* §4.5 — a flag that hands over data */
#define MAIL_MAX 32u
typedef struct { uint8_t data[MAIL_MAX]; uint8_t len; volatile uint8_t full; uint32_t lost; } mail_t;
bool    mail_isr_put(mail_t *m, const uint8_t *p, uint8_t n);  /* false: the main loop has not taken the last one */
uint8_t mail_take(mail_t *m, uint8_t *out);                     /* main loop: 0 when empty, else the length */

#ifdef __cplusplus
}
#endif
#endif
