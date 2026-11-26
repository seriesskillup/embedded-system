/* Chapter 7 project — the gateway's packet pool, its receive queue and its timers in a sorted list
 * (reference solution).
 *   bytes from the radio module -> one packet (length byte, a pause of 3 ms = a new packet)
 *   -> a block of the pool (§7.4) -> the tail of the receive queue, an intrusive FIFO list (§7.3)
 *   -> the main loop takes one packet per pass, writes it to USB as "PKT <len> <hex>", and frees the block.
 * Timers in one intrusive list sorted by deadline (§7.3): the heartbeat LED, the report, and the hold of the
 * technician's command `hold <ms>`, which stops the consumer for a while so that the pool can fill on the bench.
 * No RTOS: everything runs from rxq_poll() in the main loop. Chapter 8's front end later takes the packets.
 */
#ifndef RXQ_H
#define RXQ_H
#include "io.h"
#include "lists.h"
#ifdef __cplusplus
extern "C" {
#endif

#define PKT_MAX     26u                          /* 8 header + 16 payload + 2 CRC (Chapter 8) */
#define GAP_MS      3u                           /* a pause longer than this between two bytes: a new packet */
#define REPORT_MIN  10u
#define BEAT_MS     500u
#define LINE_MAX    32u

typedef struct {                                 /* one packet in one 32-byte block of the pool */
    link_t  link;                                /* the receive queue (§7.3) */
    uint8_t len;
    uint8_t data[PKT_MAX];
} pkt_block_t;                                   /* 4 + 1 + 26 = 31 bytes, padded to 32 on the M0+ */

enum { T_BEAT, T_REPORT, T_HOLD, T_COUNT };      /* the timer ids */

typedef struct {
    const io_t  *io;
    uint32_t     minute_ms;                      /* 60 000 in the field; 1 000 on the bench */
    /* the packet being received */
    uint8_t      buf[PKT_MAX]; uint8_t n; uint32_t last_byte_ms;
    /* §7.4 the pool and §7.3 the receive queue */
    pool_t       pool;
    fifo_t       rxq;
    /* §7.3 the timers, one sorted list */
    link_t       timers;                         /* a dummy head */
    soft_timer_t t[T_COUNT];
    bool         held, led_on;
    /* counters */
    uint32_t     received, forwarded, dropped_full, dropped_len, late_max;
    /* the console: hold <ms>, stat */
    char         line[LINE_MAX]; uint8_t len;
} rxq_t;

void rxq_init(rxq_t *g, const io_t *io, uint32_t minute_ms);
void rxq_poll(rxq_t *g);                         /* bytes in, due timers, one packet out, console */
void rxq_hold(rxq_t *g, uint32_t ms);            /* stop the consumer for ms (0: cancel the hold) */

#ifdef __cplusplus
}
#endif
#endif
