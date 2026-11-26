/* Chapter 5 project — the gateway's receive path, first half (§5.7):
 * the receive interrupt puts each byte into a ring of 64 entries (§5.2), with a mark on the first byte after a pause
 * and on the first byte after lost bytes;
 * the main loop takes the bytes out, cuts them into packets and writes one PKT line per packet; an event log of
 * 16 records keeps the newest events, written by the interrupt and by the main loop (§5.3). */
#ifndef RXP_H
#define RXP_H
#include <stdbool.h>
#include <stdint.h>
#include "io.h"
#include "rings.h"
#ifdef __cplusplus
extern "C" {
#endif

#define RX_N        64u                     /* the receive ring: a power of 2; 64 x 87 us = 5.6 ms at 115 200 baud */
#define RX_START    0x100u                  /* entry bit 8: this byte comes after a pause: a new packet starts */
#define RX_HOLE     0x200u                  /* entry bit 9: bytes were lost just before this one */
#define PKT_MAX     26u                     /* 8 header + 16 payload + 2 CRC (Chapter 8) */
#define GAP_MS      3u                      /* a pause longer than this between two bytes: a new packet */
#define LINE_MAX    32u
#define BEAT_MS     500u
#define REPORT_MIN  10u

enum { EV_BOOT = 1, EV_RX_FULL, EV_RX_OK, EV_CUT, EV_BAD_LEN, EV_BUSY };   /* event codes of the log */

typedef struct {
    uint16_t buf[RX_N];                     /* the byte in bits 0-7, RX_START in bit 8 */
    volatile uint32_t wr, rd;               /* wr: the interrupt only; rd: the main loop only */
} rx_ring_t;

typedef struct {
    const io_t *io;
    uint32_t minute_ms;
    /* the interrupt's side: only rxp_isr_byte writes these */
    rx_ring_t rx;
    uint32_t last_byte_ms;
    volatile uint32_t drops;                /* bytes that found the ring full */
    bool hole;                              /* a byte was lost: the next stored byte carries RX_HOLE */
    volatile bool full_logged;              /* one RX_FULL event per burst: the interrupt sets it, the main loop clears it */
    /* the main loop's side */
    uint8_t pkt[PKT_MAX]; uint8_t n;        /* the packet being assembled */
    bool skip;                              /* after a hole: throw bytes away up to the next pause */
    uint32_t bytes, packets, cut, bad_len, fill_max;
    evlog_t log;                            /* the interrupt and the main loop both write it: OVERWRITE + critical section */
    char line[LINE_MAX]; uint8_t len;
    uint32_t beat_at, report_at; bool led;
} rxp_t;

void rxp_init(rxp_t *g, const io_t *io, uint32_t minute_ms);
void rxp_isr_byte(rxp_t *g, uint8_t b, uint32_t now_ms);      /* the producer: the receive interrupt only */
void rxp_poll(rxp_t *g);                                       /* the consumer: one pass of the main loop */
#ifdef __cplusplus
}
#endif
#endif
