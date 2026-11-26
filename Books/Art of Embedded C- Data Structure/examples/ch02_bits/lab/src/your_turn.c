/* Chapter 2 labs — your tasks. This is the only file you change.
 * Each function starts empty (or wrong); the lab and pc/check_your_turn.c print WRONG until it is right.
 * Sample answers: Lab Manual, Chapter 2, "Your turn: sample answers". */
#include "your_turn.h"

/* ---- Lab 2.1 ---- */
int popcount_nibble_mine(uint32_t x)
{
    (void)x;
    return 0;                                       /* your code */
}

/* ---- Lab 2.2 ---- */
size_t holes_list_mine(const seqwin_t *w, uint16_t *out)
{
    (void)w; (void)out;
    return 0;                                       /* your code */
}

/* ---- Lab 2.3 ---- */
uint32_t ev_take_some_mine(volatile uint32_t *f, uint32_t mask)
{
    uint32_t ev = *f & mask;                        /* WRONG on purpose: the clear is a read-modify-write */
    *f &= ~mask;                                    /* that an interrupt can cut in two */
    return ev;
}

/* ---- Lab 2.4 ---- */
uint32_t best_loads_gray_mine(const uint8_t *watt, const uint8_t *value, unsigned n, uint32_t limit_w)
{
    (void)watt; (void)value; (void)n; (void)limit_w;
    return 0;                                       /* your code */
}
