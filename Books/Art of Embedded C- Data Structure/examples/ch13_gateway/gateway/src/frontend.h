/* Chapter 8 project, extended in Chapter 13 — the packet front end of the radio gateway (reference solution).
 * Bytes from the radio module -> one packet (length byte, gap of 3 ms = a new packet) -> the CRC (§8.1.3)
 * -> the type table (§8.2) -> the node table (§8.3, §8.4) -> repeats dropped by sequence number -> one record line.
 * The list of joined nodes is kept in flash, in two copies with a sequence number and a CRC (§8.1.3).
 */
#ifndef FRONTEND_H
#define FRONTEND_H
#include "io.h"
#include "hashcrc.h"
#include "bits.h"                              /* Chapter 13: the duplicate window of Chapter 2 */
#ifdef __cplusplus
extern "C" {
#endif

#define MAX_NODES   16u
#define GAP_MS      3u                         /* a pause longer than this between two bytes: a new packet */
#define CFG_MAGIC   0xC0F1u
#define CFG_VERSION 1u

/* Chapter 13: the record keeps Chapter 2's duplicate window (12 bytes) instead of Chapter 8's last_seq, so that a
 * packet that comes late, but within 64 numbers, is kept, and only true repeats are dropped. */
typedef struct { uint32_t id; uint32_t last_ms; seqwin_t win; uint8_t used; } node_rec_t;   /* 24 bytes */
#define PKT_NBR   'N'                          /* Chapter 13: a mesh report, payload heard, fair, poor (3 x 32 bits) */
#define FE_GW_ID  0xFFFFFFFFu                  /* the ID of the gateway's own radio module in an 'N' packet: vertex 16 */
typedef struct {
    uint32_t ok, bad_crc, bad_len, unknown_type, unknown_node, repeat, joined, table_full;
    uint32_t late, lost, resync, mesh;          /* Chapter 13: the window's counts, and the mesh reports */
} fe_stats_t;

typedef struct {
    const io_t *io;
    uint8_t    buf[PKT_MAX];                    /* the packet being received */
    uint8_t    n;                               /* bytes in buf */
    uint32_t   last_byte_ms;
    ht_t       ht;                              /* node ID -> node number (§8.4) */
    node_rec_t node[MAX_NODES];                 /* the node number is the index (§8.2) */
    uint32_t   cfg_seq;                         /* the sequence number of the newest copy in flash */
    uint8_t    cfg_copy;                        /* that copy: 0 = A, 1 = B */
    fe_stats_t st;
} fe_t;

int  fe_init(fe_t *g, const io_t *io);         /* loads the configuration: returns the copy used, or -1 (none valid) */
void fe_feed(fe_t *g, uint8_t byte);           /* one byte from the radio module */
void fe_packet(fe_t *g, const uint8_t *pkt, uint8_t len);   /* one whole packet, with its CRC */
void fe_forget_silent(fe_t *g, uint32_t max_age_ms);         /* remove nodes not heard for max_age_ms */
void fe_forget(fe_t *g, uint8_t num);                        /* remove one node now (Chapter 9); no save */
bool fe_cfg_save(fe_t *g);                     /* writes the older copy */
void fe_put_stats(const fe_t *g);              /* one line "STAT ..." */

#ifdef __cplusplus
}
#endif
#endif
