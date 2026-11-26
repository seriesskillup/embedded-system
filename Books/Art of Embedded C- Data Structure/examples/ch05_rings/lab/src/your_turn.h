/* Chapter 5 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "rings.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lab 5.1: the Arduino core's design: 8-bit indices that wrap at 64, one slot always empty */
typedef struct { uint8_t buf[64]; volatile uint8_t head, tail; } iring_t;
void     iring_init_mine(iring_t *r);
bool     iring_put_mine(iring_t *r, uint8_t b);                  /* false when full: 63 bytes */
bool     iring_get_mine(iring_t *r, uint8_t *b);                 /* false when empty */

/* Lab 5.2: the newest k records of the log, oldest first, without removing them (the `log` command) */
size_t   ev_newest_mine(const evlog_t *l, size_t k, ev_t *out);

/* Lab 5.3: put up to n bytes into the byte ring with ONE publish of wr; return how many fit */
uint32_t rb_put_block_mine(ring_t *r, const uint8_t *src, uint32_t n);

/* Lab 5.4: the processing budget of one half, in microseconds, with a margin in percent */
uint32_t pp_budget_us_mine(uint32_t half_bytes, uint32_t byte_us, uint32_t margin_pct);

#ifdef __cplusplus
}
#endif
#endif
