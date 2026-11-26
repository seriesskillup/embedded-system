/* Chapter 4 — the other designs of the design-choice tables and the "three possible solutions" tables.
 * Each one is written with PREEMPT() points where the compiler's code has separate loads and stores,
 * so that the host model (irq_model.c) can fire the interrupt there. Host-test and target. */
#ifndef CONTRAST_H
#define CONTRAST_H
#include <stdbool.h>
#include <stdint.h>
#include "shared.h"
#ifdef __cplusplus
extern "C" {
#endif
/* §4.2 the main loop takes the count and writes 0: two writers */
uint32_t cnt_take_reset_plain(volatile uint32_t *n);           /* load, store 0: an increment in between is lost */
uint32_t cnt_take_reset_crit(volatile uint32_t *n);            /* the same inside a critical section */
void     cnt_isr_inc_split(volatile uint32_t *n);               /* what `(*n)++` is: load, add, store */
/* §4.3 a 64-bit value read with two loads */
uint64_t ms64_read_plain(const ms64_t *t);                      /* lo, then hi: torn at the wrap */
uint64_t ms64_read_crit(const ms64_t *t);                       /* both loads inside a critical section */
/* §4.4 the record: a copy with no protection, and the sequence counter */
void rxstat_copy_plain(const rxstat_t *s, rxstat_t *out);
typedef struct { volatile uint32_t seq; rxstat_t s; } rxseq_t;  /* seq is odd while the interrupt writes */
void     rxseq_isr_packet(rxseq_t *r, uint32_t len, bool crc_ok, uint32_t now_ms);
uint32_t rxseq_copy(const rxseq_t *r, rxstat_t *out);          /* returns the number of retries */
/* §4.5 a wait loop on a flag that is not volatile, and on one that is; the interrupt sets them */
extern uint8_t          g_flag_plain;
extern volatile uint8_t g_flag_vol;
uint32_t spin_plain(uint32_t max);                              /* the compiler may load the flag once */
uint32_t spin_volatile(uint32_t max);                           /* one load per pass */
#ifdef __cplusplus
}
#endif
#endif
