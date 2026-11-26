/* Chapter 13 — the field gateway, put together: one firmware from the projects of Chapters 2 to 12.
 *
 *   two interrupts                     the main loop (gw_poll), one pass at a time
 *   ------------------------------     -------------------------------------------------------------------------
 *   tick, 1 ms:  the 64-bit uptime     the receive path: ring entries -> packets -> pool blocks -> queue  (Ch 5, 7)
 *                (Ch 4)                one packet per pass to the front end: CRC, type table, node table    (Ch 8)
 *   radio, per byte: the ring, the     the duplicate window of each node                                    (Ch 2)
 *                byte count, an event  the timers: silence checks, save, report, LED, minute, mesh          (Ch 9)
 *                flag (Ch 2, 4, 5)     the node list, the console's trie, the output ring                   (Ch 10)
 *                                      the field statistics and the irrigation alarm                        (Ch 11)
 *                                      the mesh table: routes, groups, the broadcast tree                   (Ch 12)
 *                                      the settings and their undo, the dry-spell watch                     (Ch 6)
 *                                      the box temperature: the NTC table, the last hour                    (Ch 3)
 *
 * Every shared variable has one writer, or a critical section of Chapter 4: Table 13.8 of the book lists them.
 * No RTOS, no malloc, no recursion. The logic reaches the hardware only through io_t (io.h).
 */
#ifndef GW_H
#define GW_H
#include "io.h"
#include "bits.h"
#include "arrays.h"
#include "history.h"
#include "shared.h"
#include "rx.h"
#include "cfg.h"
#include "frontend.h"
#include "heap.h"
#include "bst.h"
#include "stats.h"
#include "mesh.h"
#ifdef __cplusplus
extern "C" {
#endif

/* the console's 17 words, in alphabetical order: the trie in cmd_trie.c gives these numbers */
enum { CMD_HEARD, CMD_HOLD, CMD_LIST, CMD_LOG, CMD_MESH, CMD_NODE, CMD_REMOVE, CMD_SAVE, CMD_SET, CMD_SHOW,
       CMD_SPELL, CMD_STAT, CMD_STATUS, CMD_TEMP, CMD_TIME, CMD_TIMERS, CMD_UNDO, CMD_COUNT };
#define CMD_TRIE_NODES 60u
extern const trie_node_t cmd_trie[CMD_TRIE_NODES];   /* cmd_trie.c, made by pc/make_cmd_trie.c */

enum { T_SAVE = MAX_NODES, T_REPORT, T_BEAT, T_MINUTE, T_MESH };   /* timer ids: 0..15 = the silence check of node n */
enum { EVF_RX = 1u << 0 };                         /* event flags of the radio interrupt (Chapter 2, §2.4) */
#define BEAT_MS     500u                           /* the heartbeat LED toggles every 500 ms */
#define BINS        FEN_N                          /* 64 moisture bins of 64 raw units (12-bit values) */
#define BIN_SHIFT   6u
#define HOUR_MIN    60u
#define LOG_LINES   10u
#define LINE_MAX    64u                            /* a console line typed by the technician */
#define OBUF        1024u                          /* the output ring: a power of 2 */
#define GEN_NONE    0xFFu

typedef struct { uint8_t num; uint16_t seq, mean; } logrec_t;

typedef struct {
    io_t       io;                                 /* the port, with the front end's hooks set */
    io_t       part_io;                            /* the same, but put_line goes to the console (settings, mesh) */
    uint32_t   minute_ms;                          /* 60 000 in the field; 1 000 on the bench */
    /* written by the interrupts (Table 13.3) */
    ms64_t     uptime;                             /* the tick interrupt only (Chapter 4, §4.3) */
    volatile uint32_t events;                      /* the radio interrupt posts, the main loop takes all (Chapter 2, §2.4) */
    rx_t       rx;                                 /* the receive path (Chapters 4, 5, 7): see rx.h for its writers */
    /* the rest: the main loop only */
    fe_t       fe;                                 /* Chapter 8: packets, node table, node records, flash */
    iheap_t    timers;                             /* Chapter 9 */
    uint32_t   late_max;
    bool       led_on;
    tree_t     tree;                               /* Chapter 10: the node list in ID order */
    bool       dirty;
    fenwick_t  field;                              /* Chapter 11: the field */
    uint8_t    bin[MAX_NODES];
    uint8_t    counted;
    bool       alarm;
    segmin_t   dry;
    uint16_t   minute_low;
    uint8_t    dry_next, dry_minutes;
    set32      heard;                              /* Chapter 2: the nodes heard this report period */
    set32      mesh_known;                         /* Chapter 12: the nodes that ever sent a mesh report */
    meshgw_t   mesh;                               /* Chapter 12 */
    cfg_t      cfg;                                /* Chapter 6: the settings, the undo stack, the dry-spell watch */
    history_t  box;                                /* Chapter 3: the box temperature, one sample per minute */
    uint32_t   box_out;                            /* readings outside the NTC table */
    int16_t    box_now; bool box_ok;
    /* the console (Chapter 10) */
    char       line[LINE_MAX]; uint8_t len;
    char       obuf[OBUF]; uint16_t o_head, o_tail;
    uint32_t   o_dropped;
    uint8_t    gen;
    tkey_t     gen_key, gen_hi; bool gen_first; uint8_t gen_count;
    uint32_t   gen_base, gen_off; uint8_t gen_id;
    logrec_t   log[LOG_LINES]; uint8_t log_n, log_head;
    int32_t    clock_min;
    uint32_t   clock_set_ms;
    uint8_t    pkt[PKT_MAX];                       /* the packet taken from the receive queue this pass */
} gw_t;

int      gw_init(gw_t *g, const io_t *io, uint32_t minute_ms);   /* the front end's copy in flash, or -1 */
void     gw_isr_tick(gw_t *g);                     /* the tick interrupt, every 1 ms */
void     gw_isr_radio_byte(gw_t *g, uint8_t b);    /* the radio interrupt: one byte from Serial1 */
void     gw_console_char(gw_t *g, char c);         /* one character from the technician's terminal */
void     gw_poll(gw_t *g);                         /* one pass of the main loop */
bool     gw_remove(gw_t *g, uint32_t id);
uint32_t gw_next_deadline(const gw_t *g);
uint8_t  gw_percentile_bin(const gw_t *g, uint32_t pct);
uint16_t gw_driest_hour(const gw_t *g);
uint64_t gw_uptime_ms(const gw_t *g);

#ifdef __cplusplus
}
#endif
#endif
