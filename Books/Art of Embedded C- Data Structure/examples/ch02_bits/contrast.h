/* Chapter 2 — the weak versions of the design choices, kept to measure them. Not for use. */
#ifndef CONTRAST_H
#define CONTRAST_H
#include "bits.h"
#ifdef __cplusplus
extern "C" {
#endif
/* §2.2 one bool per node */
typedef struct { bool heard[16]; } heard_bool_t;
unsigned heard_bool_missing(const heard_bool_t *h, const bool *known, uint8_t *out);
/* §2.3 keep only the last sequence number: anything not newer is dropped */
typedef struct { uint16_t last; bool started; } lastseq_t;
bool lastseq_accept(lastseq_t *l, uint16_t seq);
/* §2.3 a list of the last 64 sequence numbers: a linear search per packet */
typedef struct { uint16_t seq[64]; uint8_t n, next; } seqlist_t;
bool seqlist_accept(seqlist_t *l, uint16_t seq, uint32_t *compares);
/* §2.4 the main loop clears one flag with a read-modify-write; the hook runs between the read and the write */
void ev_clear_rmw(volatile uint32_t *f, uint32_t bit, void (*irq_hook)(void));
#ifdef __cplusplus
}
#endif
#endif
