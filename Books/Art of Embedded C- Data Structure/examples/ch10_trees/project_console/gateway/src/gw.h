/* Chapter 10 project — the gateway's node list and service console (reference solution).
 * On top of the timer service of Chapter 9 (one heap with a position table) and the packet front end of Chapter 8:
 *   1. the node list in ID order: a search tree of 16 nodes (§10.2), read out with loops (§10.3), rebuilt
 *      balanced at every save;
 *   2. the console on the USB port: the first word of a line goes to a trie in flash (§10.4), the command number
 *      to a table of handlers; unique short forms work, ambiguous ones are refused with the matching commands.
 * No RTOS: everything runs from gw_poll() in the main loop. The console never blocks: a long answer is written
 * one line per pass, as much as the USB buffer takes.
 */
#ifndef GW_H
#define GW_H
#include "frontend.h"
#include "heap.h"
#include "bst.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {                                   /* the console's port: the USB serial port and the user LED */
    size_t (*room)(void);                          /* how many bytes the USB buffer takes now */
    void   (*write)(const char *s, size_t n);      /* write n <= room() bytes; never blocks */
    void   (*led)(bool on);
} con_io_t;

enum { CMD_LIST, CMD_LOG, CMD_NODE, CMD_REMOVE, CMD_SAVE, CMD_STAT, CMD_STATUS, CMD_TIME, CMD_TIMERS, CMD_COUNT };
extern const trie_node_t cmd_trie[32];             /* cmd_trie.c, made by pc/make_cmd_trie.c */

enum { T_SAVE = MAX_NODES, T_REPORT, T_BEAT };     /* timer ids: 0..15 = the silence check of node n (Chapter 9) */
#define REPORT_MIN  10u                            /* a report every 10 minutes */
#define BEAT_MS     500u                           /* the heartbeat LED toggles every 500 ms */
#define LOG_LINES   10u
#define LINE_MAX    64u
#define OBUF        128u                           /* the output ring: a power of 2, at most 256 */
#define GEN_NONE    0xFFu

typedef struct { uint8_t num; uint16_t seq, mean; } logrec_t;

typedef struct {
    fe_t       fe;                                 /* Chapter 8: packets, node table, node records, flash */
    io_t       io;                                 /* the front end's port, with the on_node hook set */
    const con_io_t *con;
    uint32_t   minute_ms;                          /* 60 000 in the field; 1 000 on the bench */
    uint32_t   boot_ms;
    /* Chapter 9: the timers */
    iheap_t    timers;                             /* one heap, one position per timer id */
    uint32_t   late_max;                           /* the worst lateness of a timer so far, ms */
    bool       led_on;
    /* 1. the node list in ID order */
    tree_t     tree;
    bool       dirty;                              /* the list changed since the last save */
    /* 2. the console */
    char       line[LINE_MAX]; uint8_t len;        /* the line being typed */
    char       obuf[OBUF]; uint8_t o_head, o_tail; /* the output ring: lines wait here for room on USB */
    uint32_t   o_dropped;                          /* lines that did not fit (never more than a few) */
    uint8_t    gen;                                /* a long answer still running: CMD_LIST, CMD_TIMERS, or GEN_NONE */
    tkey_t     gen_key, gen_hi; bool gen_first; uint8_t gen_count;
    uint32_t   gen_base, gen_off; uint8_t gen_id;
    logrec_t   log[LOG_LINES]; uint8_t log_n, log_head;
    int32_t    clock_min;                          /* the time of day in minutes at clock_set_ms, or -1 */
    uint32_t   clock_set_ms;
} gw_t;

int      gw_init(gw_t *g, const io_t *radio_io, const con_io_t *con, uint32_t minute_ms);  /* the front end's copy, or -1 */
void     gw_radio_byte(gw_t *g, uint8_t b);        /* one byte from the radio module */
void     gw_console_char(gw_t *g, char c);         /* one character from the technician's terminal */
void     gw_poll(gw_t *g);                         /* run the due timers, then write the console's output */
bool     gw_remove(gw_t *g, uint32_t id);          /* the technician removes a node: its timer, its tree node */
uint32_t gw_next_deadline(const gw_t *g);          /* the deadline of a[0]: the main loop may sleep until then */
uint8_t  gw_height(const gw_t *g);

#ifdef __cplusplus
}
#endif
#endif
