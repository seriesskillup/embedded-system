/* Chapter 4 — the other designs (see contrast.h). */
#include "contrast.h"

uint32_t cnt_take_reset_plain(volatile uint32_t *n)
{
    uint32_t t = *n;                         /* ldr */
    PREEMPT();                               /* an increment here is overwritten by the 0 */
    *n = 0u;                                 /* str */
    return t;
}

uint32_t cnt_take_reset_crit(volatile uint32_t *n)
{
    CRIT_ENTER();
    uint32_t t = *n;
    PREEMPT();
    *n = 0u;
    CRIT_EXIT();
    return t;
}

void cnt_isr_inc_split(volatile uint32_t *n)
{
    uint32_t t = *n;                         /* ldr  r3, [r2]  */
    PREEMPT();
    t = t + 1u;                              /* adds r3, #1    */
    PREEMPT();
    *n = t;                                  /* str  r3, [r2]  */
}

uint64_t ms64_read_plain(const ms64_t *t)
{
    uint32_t lo = t->lo;
    PREEMPT();                               /* a tick at the wrap: lo is old, hi is new */
    uint32_t hi = t->hi;
    return ((uint64_t)hi << 32) | lo;
}

uint64_t ms64_read_crit(const ms64_t *t)
{
    CRIT_ENTER();
    uint32_t lo = t->lo;
    PREEMPT();
    uint32_t hi = t->hi;
    CRIT_EXIT();
    return ((uint64_t)hi << 32) | lo;
}

void rxstat_copy_plain(const rxstat_t *s, rxstat_t *out)
{
    out->packets = s->packets;  PREEMPT();
    out->bytes   = s->bytes;    PREEMPT();
    out->crc_err = s->crc_err;  PREEMPT();
    out->last_ms = s->last_ms;
}

void rxseq_isr_packet(rxseq_t *r, uint32_t len, bool crc_ok, uint32_t now_ms)
{
    r->seq = r->seq + 1u;                    /* odd: a write is in progress */
    COMPILER_BARRIER();
    rxstat_isr_packet(&r->s, len, crc_ok, now_ms);
    COMPILER_BARRIER();
    r->seq = r->seq + 1u;                    /* even: done */
}

uint32_t rxseq_copy(const rxseq_t *r, rxstat_t *out)
{
    uint32_t retries = 0, s1;
    for (;;) {
        s1 = r->seq;                         /* on one core the main loop never sees an odd value: the */
        COMPILER_BARRIER();                  /* interrupt runs to its end before the main loop goes on */
        out->packets = r->s.packets;  PREEMPT();
        out->bytes   = r->s.bytes;    PREEMPT();
        out->crc_err = r->s.crc_err;  PREEMPT();
        out->last_ms = r->s.last_ms;
        COMPILER_BARRIER();
        if (r->seq == s1 && (s1 & 1u) == 0u) return retries;
        retries++;                           /* the interrupt came during the copy: copy again */
    }
}

uint8_t          g_flag_plain;
volatile uint8_t g_flag_vol;

uint32_t spin_plain(uint32_t max)
{
    uint32_t i = 0;
    while (i < max && g_flag_plain == 0u) i++;   /* the compiler may load the flag once, before the loop */
    return i;
}

uint32_t spin_volatile(uint32_t max)
{
    uint32_t i = 0;
    while (i < max && g_flag_vol == 0u) i++;     /* volatile: one load per pass */
    return i;
}
