/* Chapter 5 labs — your tasks. This is the only file you change.
 * Each function starts empty (or wrong); the lab and pc/check_your_turn.c print WRONG until it is right.
 * Sample answers: Lab Manual, Chapter 5, "Your turn: sample answers". */
#include "your_turn.h"

/* ---- Lab 5.1 ---- */
void iring_init_mine(iring_t *r) { r->head = 0u; r->tail = 0u; }

bool iring_put_mine(iring_t *r, uint8_t b)
{
    (void)r; (void)b;
    return false;                                   /* your code */
}

bool iring_get_mine(iring_t *r, uint8_t *b)
{
    (void)r; (void)b;
    return false;                                   /* your code */
}

/* ---- Lab 5.2 ---- */
size_t ev_newest_mine(const evlog_t *l, size_t k, ev_t *out)
{
    (void)l; (void)k; (void)out;
    return 0;                                       /* your code */
}

/* ---- Lab 5.3 ---- */
uint32_t rb_put_block_mine(ring_t *r, const uint8_t *src, uint32_t n)
{
    (void)r; (void)src; (void)n;
    return 0;                                       /* your code */
}

/* ---- Lab 5.4 ---- */
uint32_t pp_budget_us_mine(uint32_t half_bytes, uint32_t byte_us, uint32_t margin_pct)
{
    (void)half_bytes; (void)byte_us; (void)margin_pct;
    return 0;                                       /* your code */
}
