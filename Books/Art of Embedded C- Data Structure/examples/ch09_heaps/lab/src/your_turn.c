/* Chapter 9 labs — YOUR TURN.
 * This is the only file you change for the lab tasks. Each function starts as a simple version,
 * so the sketch builds and runs as it is. The menu runs your version next to the book's.
 * Sample answers, with the reason for each result: the Lab Manual of Chapter 9
 * (Lab-Manual/ch-9_lab-manual.md).
 * No board yet? pc/check_your_turn.c checks on the PC that your functions give the right results.
 */
#include "your_turn.h"

/* ---- Lab 9.1, your turn: build a heap in O(n) ---- */
void yt_heapify(theap_t *h)
{
    (void)h;                                       /* replace: let every parent sink, last parent first */
}

/* ---- Lab 9.2, your turn: change a deadline in place ---- */
bool yt_change(iheap_t *q, uint8_t id, uint32_t deadline)
{
    if (id >= IHEAP_IDS || q->pos[id] == NIL8) return false;
    q->h.a[q->pos[id]].deadline = deadline;        /* replace: the timer is now in the wrong place */
    return true;
}

/* ---- Lab 9.3, your turn: when does the wheel fire next? ---- */
uint32_t yt_wheel_next(const wheel_t *w)
{
    (void)w;
    return 1u;                                     /* replace: this is only a guess */
}
