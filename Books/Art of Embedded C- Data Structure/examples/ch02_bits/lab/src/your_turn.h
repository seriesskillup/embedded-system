/* Chapter 2 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "bits.h"

#ifdef __cplusplus
extern "C" {
#endif
/* Lab 2.1: popcount with a table of 16 entries, one nibble (4 bits) at a time: always 8 steps */
int      popcount_nibble_mine(uint32_t x);
/* Lab 2.2: the sequence numbers missing in a node's window, oldest first (head - 63 .. head); returns how many */
size_t   holes_list_mine(const seqwin_t *w, uint16_t *out);
/* Lab 2.3: take only the events in mask, leave the others pending; atomic against the interrupt */
uint32_t ev_take_some_mine(volatile uint32_t *f, uint32_t mask);
/* Lab 2.4: the same answer as best_loads, visiting the subsets in Gray-code order: one load changes per step */
uint32_t best_loads_gray_mine(const uint8_t *watt, const uint8_t *value, unsigned n, uint32_t limit_w);
#ifdef __cplusplus
}
#endif
#endif
