/* Chapter 1 — the other designs (see contrast.h). */
#include "contrast.h"

/* A block: a 4-byte header (size of the whole block, bit 0 = in use), then the data. Sizes are multiples of 4. */
static uint32_t hdr(const ffheap_t *h, size_t at) { const uint8_t *b = h->mem + at; return (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24; }
static void set_hdr(ffheap_t *h, size_t at, uint32_t v) { uint8_t *b = h->mem + at; b[0] = (uint8_t)v; b[1] = (uint8_t)(v >> 8); b[2] = (uint8_t)(v >> 16); b[3] = (uint8_t)(v >> 24); }

void ff_init(ffheap_t *h) { set_hdr(h, 0, FF_SIZE); h->scans_max = 0; }   /* one free block: the whole arena */

void *ff_alloc(ffheap_t *h, size_t n)
{
    size_t need = (n + 4u + 3u) & ~(size_t)3u;            /* the header, rounded up to 4 */
    uint32_t scans = 0;
    for (size_t at = 0; at < FF_SIZE; at += hdr(h, at) & ~1u) {   /* first fit: walk the blocks in order */
        scans++;
        uint32_t s = hdr(h, at);
        if ((s & 1u) || s < need) continue;
        if (s - need >= 8u) { set_hdr(h, at + need, (uint32_t)(s - need)); s = (uint32_t)need; }   /* split */
        set_hdr(h, at, s | 1u);
        if (scans > h->scans_max) h->scans_max = scans;
        return h->mem + at + 4u;
    }
    if (scans > h->scans_max) h->scans_max = scans;
    return NULL;
}

void ff_free(ffheap_t *h, void *p)
{
    size_t at = (size_t)((uint8_t *)p - h->mem) - 4u;
    set_hdr(h, at, hdr(h, at) & ~1u);
    for (size_t a = 0; a < FF_SIZE; ) {                   /* merge every run of free neighbours */
        uint32_t s = hdr(h, a);
        if (!(s & 1u)) {
            size_t b = a + s;
            while (b < FF_SIZE && !(hdr(h, b) & 1u)) { s += hdr(h, b); b = a + s; }
            set_hdr(h, a, s);
        }
        a += s & ~1u;
    }
}

size_t ff_free_total(const ffheap_t *h)
{
    size_t t = 0;
    for (size_t at = 0; at < FF_SIZE; at += hdr(h, at) & ~1u) if (!(hdr(h, at) & 1u)) t += hdr(h, at) - 4u;
    return t;
}
size_t ff_largest(const ffheap_t *h)
{
    size_t m = 0;
    for (size_t at = 0; at < FF_SIZE; at += hdr(h, at) & ~1u) if (!(hdr(h, at) & 1u) && hdr(h, at) - 4u > m) m = hdr(h, at) - 4u;
    return m;
}

uint16_t ntc_adc_ram[NTC_POINTS] = {
    420, 532, 662, 812, 980, 1172, 1380, 1598, 1822, 2048, 2267,
    2476, 2672, 2851, 3013, 3157, 3283, 3394, 3490, 3572, 3642 };

uint32_t rec_packed_id(const rec_packed_t *r) { return r->id; }
_Static_assert(sizeof(rec_packed_t) == 12u, "packed: 12 bytes, no padding");
