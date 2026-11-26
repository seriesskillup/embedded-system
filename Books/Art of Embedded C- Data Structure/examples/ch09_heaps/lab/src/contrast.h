/* Chapter 9 — the weak versions of the design choices, with operation counters. For tests and labs only. */
#ifndef CH9_CONTRAST_H
#define CH9_CONTRAST_H
#include "heap.h"
/* §9.2: timers in a sorted array (earliest first), with a move counter; the heap with a swap counter */
typedef struct { tmr_t a[HEAP_CAP]; uint8_t n; } tsorted_t;
bool sorted_push(tsorted_t *s, tmr_t t, uint32_t *moves);
bool sorted_pop(tsorted_t *s, tmr_t *out, uint32_t *moves);
bool heap_push_count(theap_t *h, tmr_t t, uint32_t *swaps);
bool heap_pop_count(theap_t *h, tmr_t *out, uint32_t *swaps);
/* §9.3: cancel in a plain heap: search the array for the id (O(n)), then remove at that index */
bool heap_cancel_scan(theap_t *h, uint8_t id, uint32_t *compares, uint32_t *swaps);
#endif
