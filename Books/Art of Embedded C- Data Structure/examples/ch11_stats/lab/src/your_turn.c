/* Chapter 11 labs — YOUR TURN.
 * This is the only file you change for the lab tasks. Each function starts as a simple version,
 * so the sketch builds and runs as it is. The menu runs your version next to the book's.
 * Sample answers, with the reason for each result: the Lab Manual of Chapter 11
 * (Rev-0/Lab-Manual/ch-11_lab-manual.md).
 * No board yet? pc/check_your_turn.c checks on the PC that your functions give the right results.
 */
#include "your_turn.h"

/* ---- Lab 11.1, your turn: a percentile from the Fenwick tree ---- */
uint16_t yt_percentile_bin(const fenwick_t *f, uint32_t total, uint32_t p)
{
    (void)total; (void)p;
    return fen_find(f, 1u);                        /* replace: this is the lowest value, not the p-th percentile */
}

/* ---- Lab 11.2, your turn: the minimum of the last m minutes ---- */
uint16_t yt_window_min(const segmin_t *s, uint16_t next, uint16_t m)
{
    (void)next; (void)m;
    return s->t[1];                                /* replace: this is the minimum of all 64 minutes */
}
