/* Chapter 2 — the weak versions (see contrast.h). */
#include "contrast.h"

unsigned heard_bool_missing(const heard_bool_t *h, const bool *known, uint8_t *out)
{
    unsigned n = 0;
    for (unsigned k = 0; k < 16u; k++) if (known[k] && !h->heard[k]) out[n++] = (uint8_t)k;   /* 16 tests, always */
    return n;
}

bool lastseq_accept(lastseq_t *l, uint16_t seq)
{
    if (!l->started) { l->started = true; l->last = seq; return true; }
    uint16_t ahead = (uint16_t)(seq - l->last);
    if (ahead == 0u || ahead >= 0x8000u) return false;    /* a repeat, OR A LATE PACKET: dropped */
    l->last = seq;
    return true;
}

bool seqlist_accept(seqlist_t *l, uint16_t seq, uint32_t *compares)
{
    for (uint8_t i = 0; i < l->n; i++) { (*compares)++; if (l->seq[i] == seq) return false; }
    l->seq[l->next] = seq; l->next = (uint8_t)((l->next + 1u) & 63u);
    if (l->n < 64u) l->n++;
    return true;
}

void ev_clear_rmw(volatile uint32_t *f, uint32_t bit, void (*irq_hook)(void))
{
    uint32_t r = *f;                                      /* 1. read */
    if (irq_hook) irq_hook();                             /*    an interrupt posts another event here */
    *f = r & ~bit;                                        /* 2. write back: the new event is lost */
}
