/* Chapter 8 — Direct Tables and Hash Tables, on the radio gateway (and the CRC of §8.1.4). Portable C17, no heap.
 *
 * The packets of the nodes (binary, little-endian fields, CRC at the end, most significant byte first):
 *   [0] type  [1..4] node ID (32 bits)  [5..6] seq  [7] len  [8 .. 8+len) payload  [8+len, 9+len] CRC-16
 */
#ifndef HASHCRC_H
#define HASHCRC_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* the packet */
#define PKT_HDR      8u                                          /* type, ID, seq, len */
#define PKT_MAX_PAY  16u
#define PKT_MAX      (PKT_HDR + PKT_MAX_PAY + 2u)                /* 26 bytes */
enum { PKT_DATA = 'D', PKT_HELLO = 'H', PKT_JOIN = 'J' };
static inline uint32_t pkt_id(const uint8_t *p)  { return (uint32_t)p[1] | (uint32_t)p[2] << 8 | (uint32_t)p[3] << 16 | (uint32_t)p[4] << 24; }
static inline uint16_t pkt_seq(const uint8_t *p) { return (uint16_t)(p[5] | p[6] << 8); }

/* §8.2 direct-address dispatch: one handler per packet type (the type byte is the index) */
typedef void (*pkt_fn)(const uint8_t *pkt, uint8_t len);
bool dispatch(pkt_fn const table[256], const uint8_t *pkt, uint8_t len);   /* false: no handler for this type */

/* §8.3 hash functions: a 32-bit node ID -> a slot number of 'bits' bits (1 <= bits <= 31) */
static inline uint32_t hash_mul32(uint32_t key, unsigned bits)   /* one multiplication, the top bits */
{ return (key * 2654435769u) >> (32u - bits); }
static inline uint32_t hash_mix32(uint32_t key, unsigned bits)   /* multiply and xorshift, twice: every bit counts */
{
    key ^= key >> 16; key *= 0x7feb352du;
    key ^= key >> 15; key *= 0x846ca68bu;
    key ^= key >> 16;
    return key >> (32u - bits);                                  /* the top bits */
}
uint32_t fnv1a32(const void *data, size_t len);                  /* for byte strings */

/* §8.4 the node table: open addressing, a probe bound, tombstones */
#define HT_BITS      5u
#define HT_SIZE      (1u << HT_BITS)                             /* 32 slots for up to 16 nodes */
#define HT_MAX_PROBE 8u
enum { HT_EMPTY = 0, HT_USED = 1, HT_DELETED = 2 };
typedef struct { uint32_t key; uint16_t value; uint8_t state; } ht_slot_t;   /* 8 bytes */
typedef struct { ht_slot_t slot[HT_SIZE]; uint16_t count; uint16_t deleted; } ht_t;
typedef enum { HT_OK = 0, HT_FULL_PROBE = 1, HT_EXISTS = 2 } ht_status;
void      ht_init(ht_t *t);
ht_status ht_insert(ht_t *t, uint32_t key, uint16_t value);      /* HT_FULL_PROBE: no free slot within the bound */
bool      ht_find(const ht_t *t, uint32_t key, uint16_t *value, uint8_t *probes);
bool      ht_remove(ht_t *t, uint32_t key);                      /* leaves a tombstone (HT_DELETED) */
bool      seq_is_new(uint16_t *last_seq, uint16_t seq);          /* newer than the last one (wrap-safe, §8.1.3)? */

/* §8.1.4 error detection */
uint8_t  parity8(uint8_t x);
uint8_t  sum8(const uint8_t *d, size_t n);                       /* 8-bit sum, then two's complement */
uint16_t fletcher16(const uint8_t *d, size_t n);
uint16_t crc16_ccitt_bitwise(const uint8_t *d, size_t n);        /* poly 0x1021, init 0xFFFF (CRC-16/CCITT-FALSE) */
void     crc16_ccitt_make_table(uint16_t table[256]);
uint16_t crc16_ccitt_table(const uint16_t table[256], const uint8_t *d, size_t n);
extern const uint16_t crc16_table[256];                          /* the table, made on the PC, in flash */
void     pkt_put_crc(uint8_t *pkt, uint8_t len);                 /* len without the CRC; appends 2 bytes */
bool     pkt_crc_ok(const uint8_t *pkt, uint8_t len);            /* len with the CRC */

#ifdef __cplusplus
}
#endif
#endif
