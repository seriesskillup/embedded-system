/* Chapter 1 — the other designs: a first-fit heap (what malloc does), a table in RAM. Host-test and target. */
#ifndef CONTRAST_H
#define CONTRAST_H
#include "costs.h"
#ifdef __cplusplus
extern "C" {
#endif
/* §1.3 a first-fit heap on a static arena, as a small malloc: blocks with a 4-byte header, merged when freed */
#define FF_SIZE 2048u
typedef struct { uint8_t mem[FF_SIZE]; uint32_t scans_max; } ffheap_t;
void   ff_init(ffheap_t *h);
void  *ff_alloc(ffheap_t *h, size_t n);          /* NULL when no free block is large enough */
void   ff_free(ffheap_t *h, void *p);
size_t ff_free_total(const ffheap_t *h);
size_t ff_largest(const ffheap_t *h);            /* the largest free block */
/* §1.4 the mixed order, packed: no padding, but id and last_ms are misaligned */
typedef struct __attribute__((packed)) { uint8_t used; uint32_t id; uint8_t has_seq; uint32_t last_ms; uint16_t last_seq; } rec_packed_t;
uint32_t rec_packed_id(const rec_packed_t *r);   /* the Cortex-M0+ cannot load a misaligned word: four byte loads */
/* §1.5 the same table, not const: in RAM, copied from flash at start-up */
extern uint16_t ntc_adc_ram[NTC_POINTS];
#ifdef __cplusplus
}
#endif
#endif
