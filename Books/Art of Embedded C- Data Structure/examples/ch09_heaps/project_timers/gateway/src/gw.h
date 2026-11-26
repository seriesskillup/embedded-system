/* Chapter 9 project — the gateway's timer service (reference solution).
 * On top of the packet front end of Chapter 8 (frontend.c), one heap of timers with a position table (§9.2, §9.3):
 * the silence check of every soil node (ids 0..15), the save of the node list, the report and the heartbeat.
 * No RTOS: everything runs from gw_poll() in the main loop; the main loop sleeps until the next deadline.
 */
#ifndef GW_H
#define GW_H
#include "frontend.h"
#include "heap.h"
#ifdef __cplusplus
extern "C" {
#endif

enum { T_SAVE = MAX_NODES, T_REPORT, T_BEAT };     /* timer ids: 0..15 = the silence check of node n */
#define REPORT_MIN 10u                             /* a report every 10 minutes */
#define BEAT_MS    500u                            /* the heartbeat LED toggles every 500 ms */

typedef struct {
    fe_t     fe;                                   /* Chapter 8: packets, node table, node records, flash */
    io_t     io;                                   /* the front end's port, with the on_node hook set */
    void   (*led)(bool on);                        /* the heartbeat LED, or NULL */
    uint32_t minute_ms;                            /* 60 000 in the field; 1 000 on the bench */
    iheap_t  timers;                               /* one heap, one position per timer id (§9.3) */
    uint32_t late_max;                             /* the worst lateness of a timer so far, ms */
    uint32_t fired;                                /* timers run so far */
    bool     led_on, dirty;
} gw_t;

int      gw_init(gw_t *g, const io_t *radio_io, void (*led)(bool on), uint32_t minute_ms);   /* the flash copy, or -1 */
void     gw_radio_byte(gw_t *g, uint8_t b);        /* one byte from the radio module */
void     gw_poll(gw_t *g);                         /* run every timer that is due */
bool     gw_remove(gw_t *g, uint32_t id);          /* the technician removes a node now: its timer is cancelled */
uint32_t gw_next_deadline(const gw_t *g);          /* the deadline of a[0]: the main loop may sleep until then */

#ifdef __cplusplus
}
#endif
#endif
