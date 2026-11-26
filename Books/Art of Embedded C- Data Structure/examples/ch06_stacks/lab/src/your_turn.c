/* Chapter 6 labs — your tasks. This is the only file you change.
 * Each function starts empty (or wrong); the lab and pc/check_your_turn.c print WRONG until it is right.
 * Sample answers: Lab Manual, Chapter 6, "Your turn: sample answers". */
#include "your_turn.h"

/* ---- Lab 6.1 ---- */
void ur_set_mine(ur_t *u, int16_t v)
{
    u->value = v;                                   /* your code: remember the old value first */
}

bool ur_undo_mine(ur_t *u)
{
    (void)u;
    return false;                                   /* your code */
}

bool ur_redo_mine(ur_t *u)
{
    (void)u;
    return false;                                   /* your code */
}

/* ---- Lab 6.2 ---- */
void next_wetter_back_mine(const uint16_t *x, uint16_t n, uint16_t *wait)
{
    for (uint16_t i = 0; i < n; i++) {              /* the forward search: right, but O(n^2) on a drying log */
        wait[i] = 0u;
        for (uint16_t j = (uint16_t)(i + 1u); j < n; j++) if (x[j] > x[i]) { wait[i] = (uint16_t)(j - i); break; }
    }
}

/* ---- Lab 6.3 ---- */
int menu_depth_mine(const menu_t *root)
{
    (void)root;
    return 0;                                       /* your code */
}
