/* Chapter 4 project — the fake port for the host harness: console characters you type, the lines in one array,
 * a cycle count, and one fake interrupt that is both interrupts of the gateway: every call is one 1 ms tick, and
 * on the radio's schedule it delivers a packet. It runs between passes of the main loop (fake_run), or at
 * PREEMPT() points inside them (fake_run_preempt, with the model of irq_model.c). */
#ifndef IO_FAKE_H
#define IO_FAKE_H
#include <stddef.h>
#include "shd.h"
extern const io_t io_fake;
extern shd_t     *fake_g;
extern char       fake_out[1 << 20];
extern size_t     fake_out_n;
extern uint32_t   fake_sent, fake_bad, fake_sent_bytes;    /* packets the radio delivered, with a bad CRC, their bytes */
extern uint32_t   fake_every_ms;                           /* the radio sends a packet every this many ticks (0: never) */
extern uint64_t   fake_len_sum[1 << 16];                   /* bytes of packets 1..k, for the consistency check */
extern uint32_t   fake_bad_sum[1 << 16];                   /* bad CRCs of packets 1..k */
void fake_reset(shd_t *g, uint32_t every_ms);
void fake_type(const char *s);                             /* a console line (a newline is added) */
void fake_run(uint32_t ms);                                /* ms ticks, the main loop between them */
void fake_run_preempt(uint32_t ms, uint32_t every_points); /* ms ticks, fired every `every_points` PREEMPT() points */
void fake_out_clear(void);
#endif
