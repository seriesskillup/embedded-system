/* Chapter 4 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stdint.h>
#include "shared.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lab 4.1: the count since the last call, for a 16-bit counter that the interrupt increments (it wraps at 65 536) */
uint16_t cnt16_since_mine(const volatile uint16_t *n, uint16_t *last);

/* Lab 4.2: a 64-bit time from a 32-bit millisecond clock, extended by the main loop alone.
 * Call it at least once every 49.7 days. Start: e->last = e->hi = 0. */
typedef struct { uint32_t last, hi; } ext_t;
uint64_t ext_now_mine(ext_t *e, uint32_t now32);

/* Lab 4.3: a consistent copy of the record without disabling interrupts: copy until two copies agree */
void rxstat_copy_twice_mine(const rxstat_t *s, rxstat_t *out);

/* Lab 4.4: a mailbox of two slots: the interrupt fills them in turn, the main loop takes them in the same order */
typedef struct { mail_t slot[2]; uint8_t wi, ri; } mail2_t;          /* wi: interrupt only; ri: main loop only */
bool    mail2_isr_put_mine(mail2_t *m, const uint8_t *p, uint8_t n); /* false when the next slot is still full */
uint8_t mail2_take_mine(mail2_t *m, uint8_t *out);                    /* 0 when empty, else the length */

#ifdef __cplusplus
}
#endif
#endif
