/* Chapter 4 project — the gateway's shared data (§4.7).
 * Two interrupts write, the main loop reads:
 *   the tick interrupt (1 ms)    -> time        a 64-bit uptime in two words (§4.3)
 *   the radio interrupt (packet) -> rx_bytes    a counter, one writer (§4.2)
 *                                -> stat        packets, bytes, CRC errors, time of the last packet (§4.4)
 *                                -> mail        the newest packet, handed over with a flag (§4.5)
 * Everything else in shd_t is written by the main loop only. Table 4.12 of the book lists every variable,
 * its writer, its readers and its protection. */
#ifndef SHD_H
#define SHD_H
#include <stdbool.h>
#include <stdint.h>
#include "io.h"
#include "shared.h"
#ifdef __cplusplus
extern "C" {
#endif

#define SHD_LINE_MAX 24u
#define SHD_BURST_MAX 100000u                 /* ms: the longest burst the console accepts */

typedef struct {
    const io_t *io;
    /* written by the interrupts */
    ms64_t   time;                          /* the tick interrupt only */
    cnt_t    rx_bytes;                      /* the radio interrupt only */
    rxstat_t stat;                          /* the radio interrupt only; copied in a critical section */
    mail_t   mail;                          /* data and len: the radio interrupt while full == 0, the main loop while 1 */
    /* written by the main loop only (the bench's radio interrupt reads burst_until) */
    uint32_t bytes_last;                    /* cnt_since baseline of rx_bytes */
    rxstat_t at_report, at_clear;           /* baselines: the copy at the last report, and at `clear` */
    uint32_t mail_lost_seen;
    uint64_t report_at;                     /* the next report, on the 64-bit time: no wrap */
    uint32_t period_ms;
    uint32_t crit_max;                      /* the longest stat copy, in cycles: interrupts were off at most this long */
    volatile uint32_t burst_until;          /* low word of the time: the bench's radio sends a packet every tick until then */
    char line[SHD_LINE_MAX]; uint8_t len;
} shd_t;

void shd_init(shd_t *g, const io_t *io, uint32_t period_ms);
void shd_tick_isr(shd_t *g);                                          /* the tick interrupt, every 1 ms */
void shd_rx_isr(shd_t *g, const uint8_t *pkt, uint8_t n, bool crc_ok); /* the radio interrupt, once per packet */
void shd_poll(shd_t *g);                                              /* one pass of the main loop */
uint64_t shd_now(const shd_t *g);                                     /* the 64-bit time, from any context */
bool     shd_in_burst(const shd_t *g);                                /* the bench's radio interrupt: send every tick? */
#ifdef __cplusplus
}
#endif
#endif
