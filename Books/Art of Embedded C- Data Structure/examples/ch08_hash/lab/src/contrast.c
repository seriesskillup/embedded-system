/* Chapter 8 — the weak versions from the contrast boxes. For tests and labs only. */
#include "contrast.h"

pkt_fn type_find_linear(const type_entry_t *r, size_t n, uint8_t type, uint32_t *cmps)
{
    for (size_t i = 0; i < n; i++) { (*cmps)++; if (r[i].type == type) return r[i].fn; }
    return NULL;                                   /* the slowest case: an unknown type */
}

bool reg_find_linear(const reg_entry_t *r, size_t n, uint32_t key, uint16_t *value, uint32_t *cmps)
{
    for (size_t i = 0; i < n; i++) { (*cmps)++; if (r[i].key == key) { *value = r[i].value; return true; } }
    return false;
}

/* Weak: remove by marking the slot EMPTY. A key that was placed after this slot
 * in the same probe chain can no longer be found: ht_find stops at EMPTY. */
bool ht_remove_no_tombstone(ht_t *t, uint32_t key)
{
    uint32_t i = hash_mix32(key, HT_BITS);
    for (uint8_t p = 0; p < HT_MAX_PROBE; p++, i = (i + 1u) & (HT_SIZE - 1u)) {
        ht_slot_t *s = &t->slot[i];
        if (s->state == HT_EMPTY) return false;
        if (s->state == HT_USED && s->key == key) { s->state = HT_EMPTY; t->count--; return true; }
    }
    return false;
}
