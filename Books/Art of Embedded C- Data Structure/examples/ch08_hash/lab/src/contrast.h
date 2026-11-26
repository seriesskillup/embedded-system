/* Chapter 8 — the weak versions of the design choices. For tests and labs only. */
#ifndef CH07_CONTRAST_H
#define CH07_CONTRAST_H
#include "hashcrc.h"
#ifdef __cplusplus
extern "C" {
#endif
static inline uint32_t hash_mask(uint32_t key, unsigned bits) { return key & ((1u << bits) - 1u); }  /* low bits only */
static inline uint32_t hash_mod(uint32_t key, uint32_t m) { return key % m; }                        /* a division */
typedef struct { uint8_t type; pkt_fn fn; } type_entry_t;
pkt_fn type_find_linear(const type_entry_t *r, size_t n, uint8_t type, uint32_t *cmps);  /* a search over {type, handler} */
typedef struct { uint32_t key; uint16_t value; } reg_entry_t;
bool reg_find_linear(const reg_entry_t *r, size_t n, uint32_t key, uint16_t *value, uint32_t *cmps);
bool ht_remove_no_tombstone(ht_t *t, uint32_t key);             /* marks the slot EMPTY: breaks chains */
#ifdef __cplusplus
}
#endif
#endif
