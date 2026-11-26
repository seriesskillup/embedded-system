/* Chapter 9 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "heap.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lab 9.1: turn h->a[0..h->n), in any order, into a heap (every parent earlier than its children,
 *          compared with tmr_before), in O(n): let every parent sink, from the last parent to the root. */
void yt_heapify(theap_t *h);

/* Lab 9.2: give the running timer id the new deadline, in place: write it into a[pos[id]], then let the timer
 *          climb or sink, and keep pos[] right at every swap. Return false (and change nothing) if id is not running. */
bool yt_change(iheap_t *q, uint8_t id, uint32_t deadline);

/* Lab 9.3: the number of ticks from w->now until the next timer of the wheel fires (at least 1), or 0xFFFFFFFF if
 *          the wheel is empty. A slot s is visited at the ticks t > now with t % 8 == s; an entry with r rounds left
 *          fires at the (r + 1)-th of these visits. */
uint32_t yt_wheel_next(const wheel_t *w);

#ifdef __cplusplus
}
#endif
#endif
