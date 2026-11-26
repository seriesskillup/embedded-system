/* Chapter 2 project — the gateway's node bit sets (§2.7):
 * which of the 16 nodes are known and which were heard this period (one word each, §2.2), a duplicate window of
 * 64 sequence numbers per node (§2.3), and event flags that the 1 ms timer interrupt posts and the main loop
 * takes all at once (§2.4). Until Chapter 8's node table, a node's number comes from its ID: (ID − BATCH) / 16. */
#ifndef NODES_H
#define NODES_H
#include <stdbool.h>
#include <stdint.h>
#include "io.h"
#include "bits.h"
#ifdef __cplusplus
extern "C" {
#endif

#define NODES      16u
#define BATCH      0x2F31A000u                 /* the IDs of one production batch: BATCH + 16 * i */
#define PKT_MAX    26u
#define GAP_MS     3u
#define LINE_MAX   32u
#define PERIOD_MIN 5u                          /* a report period: 5 minutes, one data packet per node */
enum { EV_BEAT = 0, EV_PERIOD = 1 };           /* event flags: bit 0 has the highest priority */

typedef struct {
    const io_t *io;
    uint32_t minute_ms;
    volatile uint32_t events;                  /* posted by the timer interrupt, taken by the main loop */
    uint32_t ticks;                            /* the interrupt's own counter (only it writes) */
    set32 known, heard;                        /* §2.2: bit k = node k */
    seqwin_t win[NODES];                       /* §2.3 */
    uint32_t n_new, n_late, n_dup, n_old, n_lost, n_resync, n_bad, n_unknown, periods;
    uint8_t pkt[PKT_MAX]; uint8_t n; uint32_t last_byte_ms;
    char line[LINE_MAX]; uint8_t len;
    bool led;
} nodes_t;

void nodes_init(nodes_t *g, const io_t *io, uint32_t minute_ms);
void nodes_tick_isr(nodes_t *g);               /* the 1 ms timer interrupt */
void nodes_poll(nodes_t *g);                   /* one pass of the main loop */
#ifdef __cplusplus
}
#endif
#endif
