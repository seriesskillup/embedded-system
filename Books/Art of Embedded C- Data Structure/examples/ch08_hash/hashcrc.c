/* Chapter 8 — implementations (see hashcrc.h). */
#include "hashcrc.h"

bool dispatch(pkt_fn const table[256], const uint8_t *pkt, uint8_t len)
{
    pkt_fn f = table[pkt[0]];                      /* O(1): the type byte is the index */
    if (f == NULL) return false;                   /* no handler: an unknown type      */
    f(pkt, len);
    return true;
}

uint32_t fnv1a32(const void *data, size_t len)
{
    const uint8_t *p = (const uint8_t *)data;
    uint32_t h = 2166136261u;                      /* FNV offset basis */
    for (size_t i = 0; i < len; i++) { h ^= p[i]; h *= 16777619u; }   /* FNV prime */
    return h;
}

void ht_init(ht_t *t)
{
    for (uint32_t i = 0; i < HT_SIZE; i++) t->slot[i].state = HT_EMPTY;
    t->count = 0u; t->deleted = 0u;
}

ht_status ht_insert(ht_t *t, uint32_t key, uint16_t value)
{
    uint32_t i = hash_mix32(key, HT_BITS);
    int32_t free_at = -1;
    for (uint32_t p = 0; p < HT_MAX_PROBE; p++, i = (i + 1u) & (HT_SIZE - 1u)) {
        ht_slot_t *s = &t->slot[i];
        if (s->state == HT_USED) { if (s->key == key) return HT_EXISTS; continue; }
        if (free_at < 0) free_at = (int32_t)i;     /* first empty or deleted slot */
        if (s->state == HT_EMPTY) break;           /* the key cannot be further on */
    }
    if (free_at < 0) return HT_FULL_PROBE;         /* no free slot within the bound */
    ht_slot_t *s = &t->slot[free_at];
    if (s->state == HT_DELETED) t->deleted--;      /* a tombstone is used again */
    s->key = key; s->value = value; s->state = HT_USED;
    t->count++;
    return HT_OK;
}

bool ht_find(const ht_t *t, uint32_t key, uint16_t *value, uint8_t *probes)
{
    uint32_t i = hash_mix32(key, HT_BITS);
    for (uint8_t p = 0; p < HT_MAX_PROBE; p++, i = (i + 1u) & (HT_SIZE - 1u)) {
        const ht_slot_t *s = &t->slot[i];
        if (probes) *probes = (uint8_t)(p + 1u);
        if (s->state == HT_EMPTY) return false;    /* end of the probe chain */
        if (s->state == HT_USED && s->key == key) { if (value) *value = s->value; return true; }
    }                                              /* HT_DELETED: keep looking */
    return false;
}

bool ht_remove(ht_t *t, uint32_t key)
{
    uint32_t i = hash_mix32(key, HT_BITS);
    for (uint8_t p = 0; p < HT_MAX_PROBE; p++, i = (i + 1u) & (HT_SIZE - 1u)) {
        ht_slot_t *s = &t->slot[i];
        if (s->state == HT_EMPTY) return false;
        if (s->state == HT_USED && s->key == key) { s->state = HT_DELETED; t->count--; t->deleted++; return true; }
    }
    return false;
}

bool seq_is_new(uint16_t *last_seq, uint16_t seq)
{
    if ((int16_t)(uint16_t)(seq - *last_seq) <= 0) return false;   /* the same or older: a repeat */
    *last_seq = seq;
    return true;
}

uint8_t parity8(uint8_t x) { x ^= (uint8_t)(x >> 4); x ^= (uint8_t)(x >> 2); x ^= (uint8_t)(x >> 1); return (uint8_t)(x & 1u); }

uint8_t sum8(const uint8_t *d, size_t n)
{
    uint8_t s = 0;
    for (size_t i = 0; i < n; i++) s = (uint8_t)(s + d[i]);
    return (uint8_t)(0u - s);                      /* sum of data + checksum = 0 */
}

uint16_t fletcher16(const uint8_t *d, size_t n)
{
    uint16_t a = 0, b = 0;
    for (size_t i = 0; i < n; i++) {
        a = (uint16_t)((a + d[i]) % 255u);         /* position-blind sum        */
        b = (uint16_t)((b + a) % 255u);            /* sum of sums: sees the order */
    }
    return (uint16_t)((b << 8) | a);
}

uint16_t crc16_ccitt_bitwise(const uint8_t *d, size_t n)
{
    uint16_t crc = 0xFFFFu;
    for (size_t i = 0; i < n; i++) {
        crc ^= (uint16_t)((uint16_t)d[i] << 8);
        for (int b = 0; b < 8; b++)                /* one polynomial division step per bit */
            crc = (uint16_t)((crc & 0x8000u) ? (((uint32_t)crc << 1) ^ 0x1021u) : ((uint32_t)crc << 1));
    }
    return crc;
}

void crc16_ccitt_make_table(uint16_t table[256])
{
    for (uint16_t v = 0; v < 256u; v++) {
        uint16_t crc = (uint16_t)(v << 8);
        for (int b = 0; b < 8; b++)
            crc = (uint16_t)((crc & 0x8000u) ? (((uint32_t)crc << 1) ^ 0x1021u) : ((uint32_t)crc << 1));
        table[v] = crc;
    }
}

uint16_t crc16_ccitt_table(const uint16_t table[256], const uint8_t *d, size_t n)
{
    uint16_t crc = 0xFFFFu;
    for (size_t i = 0; i < n; i++)
        crc = (uint16_t)((crc << 8) ^ table[(uint8_t)((crc >> 8) ^ d[i])]);   /* 8 bits per step */
    return crc;
}

void pkt_put_crc(uint8_t *pkt, uint8_t len)
{
    uint16_t c = crc16_ccitt_table(crc16_table, pkt, len);
    pkt[len] = (uint8_t)(c >> 8);                  /* the high byte first */
    pkt[len + 1u] = (uint8_t)c;
}

bool pkt_crc_ok(const uint8_t *pkt, uint8_t len)
{
    if (len < PKT_HDR + 2u) return false;
    uint16_t c = crc16_ccitt_table(crc16_table, pkt, (size_t)len - 2u);
    return pkt[len - 2u] == (uint8_t)(c >> 8) && pkt[len - 1u] == (uint8_t)c;
}
