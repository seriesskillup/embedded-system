/* Chapter 13 — the receive path of the gateway: Chapters 4, 5 and 7 joined.
 *   the radio interrupt (one call per byte): the byte into a ring of 64 16-bit entries, with a mark on the first
 *   byte after a pause (a new packet) and on the first byte after lost bytes (§5.2, the Chapter 5 project); the
 *   byte count as a counter with one writer (§4.2); one RX_FULL event per burst into the event log (§5.3);
 *   the main loop: the entries out of the ring, cut into packets, each packet into a block of the pool, at the tail
 *   of the receive queue (§7.3, §7.4, the Chapter 7 project); one packet out per pass, unless `hold` stops it.
 * Whole packets then go to the front end of Chapter 8 (fe_packet). No byte is ever handled twice. */
#ifndef RX_H
#define RX_H
#include <stdbool.h>
#include <stdint.h>
#include "shared.h"
#include "rings.h"
#include "lists.h"
#include "hashcrc.h"
#ifdef __cplusplus
extern "C" {
#endif
#define RX_N      64u                          /* the receive ring: 64 x 87 us = 5.6 ms of bytes at 115 200 baud */
#define RX_START  0x100u                       /* entry bit 8: the first byte after a pause */
#define RX_HOLE   0x200u                       /* entry bit 9: bytes were lost just before this one */
#define RX_GAP_MS 3u                           /* a pause longer than this between two bytes: a new packet */
enum { RXE_BOOT = 1, RXE_FULL, RXE_CUT, RXE_BAD_LEN, RXE_POOL_FULL, RXE_HOLD };   /* the codes of the event log */

typedef struct { link_t link; uint8_t len; uint8_t data[PKT_MAX]; } rx_block_t;   /* 32 bytes on the M0+ */

typedef struct {
    /* written by the radio interrupt only (§4.2): the main loop reads them */
    uint16_t buf[RX_N];
    volatile uint32_t wr;                      /* the interrupt only */
    uint32_t last_byte_ms;                     /* the interrupt's own */
    bool hole;                                 /* the interrupt's own */
    volatile uint32_t drops;                   /* bytes that found the ring full */
    volatile bool full_logged;                 /* set by the interrupt, cleared by the main loop */
    cnt_t bytes_in;                            /* every byte the interrupt saw (Chapter 4's counter) */
    /* written by the main loop only */
    volatile uint32_t rd;
    uint8_t pkt[PKT_MAX]; uint8_t n; bool skip;
    pool_t pool;                               /* 8 blocks of 32 bytes (§7.4) */
    fifo_t queue;                              /* the packets waiting for the front end (§7.3) */
    uint32_t hold_until; bool held;
    uint32_t bytes, packets, cut, bad_len, pool_full, fill_max;
    /* written by both: a critical section in ev_put (§5.3) */
    evlog_t log;
} rx_t;

void     rx_init(rx_t *r, uint32_t now_ms);
void     rx_isr_byte(rx_t *r, uint8_t b, uint32_t now_ms);   /* the radio interrupt only */
void     rx_poll(rx_t *r, uint32_t now_ms);                   /* the main loop: entries -> packets -> the queue */
uint8_t  rx_take(rx_t *r, uint32_t now_ms, uint8_t *out);     /* the main loop: one packet, its length; 0 if none */
void     rx_hold(rx_t *r, uint32_t now_ms, uint32_t ms);      /* stop rx_take for ms (0: go on) */
static inline uint32_t rx_waiting(const rx_t *r) { return r->queue.n; }
#ifdef __cplusplus
}
#endif
#endif
