/* Chapter 4 — data shared with an interrupt (see shared.h). PREEMPT() is empty on the target. */
#include <string.h>
#include "shared.h"

/* §4.2 — the interrupt is the only writer of c->n; the main loop keeps its own `last` and subtracts.
 * Unsigned subtraction is right across the wrap of 2^32. */
uint32_t cnt_since(const cnt_t *c, uint32_t *last)
{
    uint32_t now = c->n;                     /* one aligned 32-bit load: atomic */
    uint32_t d = now - *last;
    *last = now;
    return d;
}

/* §4.3 — the interrupt writes lo, then hi when lo wraps; the main loop reads hi, lo, hi again. */
void ms64_isr_tick(ms64_t *t)
{
    uint32_t lo = t->lo + 1u;
    t->lo = lo;
    if (lo == 0u) t->hi = t->hi + 1u;        /* the carry, once every 49.7 days */
}

uint64_t ms64_read(const ms64_t *t)
{
    uint32_t h, l;                           /* the reader's own copies of hi and lo */
    do {
        h = t->hi;
        PREEMPT();
        l = t->lo;
        PREEMPT();
    } while (h != t->hi);                    /* hi changed: the tick came in between; load hi, lo, hi again */
    return ((uint64_t)h << 32) | l;
}

/* §4.4 — the interrupt updates four fields per packet; the main loop copies them inside a critical section. */
void rxstat_isr_packet(rxstat_t *s, uint32_t len, bool crc_ok, uint32_t now_ms)
{
    s->packets++;
    s->bytes += len;
    if (!crc_ok) s->crc_err++;
    s->last_ms = now_ms;
}

void rxstat_copy(const rxstat_t *s, rxstat_t *out)
{
    CRIT_ENTER();                            /* save PRIMASK, disable interrupts */
    out->packets = s->packets;  PREEMPT();
    out->bytes   = s->bytes;    PREEMPT();
    out->crc_err = s->crc_err;  PREEMPT();
    out->last_ms = s->last_ms;
    CRIT_EXIT();                             /* restore PRIMASK: a pending interrupt runs now */
}

/* §4.5 — `full` is the only volatile field. The interrupt sets it after the data; the main loop clears it
 * after its copy. The compiler barriers keep the data accesses on the right side of the flag. */
bool mail_isr_put(mail_t *m, const uint8_t *p, uint8_t n)
{
    if (m->full) { m->lost++; return false; }      /* the main loop still owns the mailbox */
    if (n == 0u || n > MAIL_MAX) return false;
    memcpy(m->data, p, n);
    m->len = n;
    COMPILER_BARRIER();                      /* the data first ... */
    m->full = 1u;                            /* ... then the flag: one byte store, atomic */
    return true;
}

uint8_t mail_take(mail_t *m, uint8_t *out)
{
    if (!m->full) return 0u;
    COMPILER_BARRIER();                      /* read the data only after the flag */
    uint8_t n = m->len;
    memcpy(out, m->data, n);
    PREEMPT();
    COMPILER_BARRIER();                      /* the copy is done before the mailbox goes back */
    m->full = 0u;
    return n;
}
