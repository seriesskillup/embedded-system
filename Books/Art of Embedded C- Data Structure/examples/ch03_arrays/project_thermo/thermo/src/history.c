/* Chapter 3 project — history (see history.h). */
#include "history.h"

/* HIST_N and HIST_N + 1 are not powers of 2, so the slots use compare and reset (§3.1.3),
 * not %: one compare per step, no division routine on the Cortex-M0+. */
static uint16_t back(uint16_t slot, uint32_t steps, uint32_t size)   /* steps < size */
{
    return (uint16_t)(slot >= steps ? slot - steps : slot + size - steps);
}

void history_init(history_t *h, uint32_t start_total)
{
    h->count  = 0u;
    h->s_head = 0u;
    h->t_head = 0u;
    h->total[0] = start_total;               /* total of the first 0 samples */
}

void history_add(history_t *h, int16_t t_dC)
{
    uint32_t add = (uint32_t)(int32_t)t_dC;              /* a negative value: 2^32 - |t|    */
    uint32_t run = h->total[h->t_head] + add;            /* modulo 2^32: may wrap (§3.3.1)  */
    h->sample[h->s_head] = t_dC;
    if (++h->s_head == HIST_N) h->s_head = 0u;
    if (++h->t_head == HIST_N + 1u) h->t_head = 0u;
    h->total[h->t_head] = run;
    h->count++;
}

uint32_t history_len(const history_t *h)
{
    return h->count < HIST_N ? h->count : HIST_N;
}

int32_t history_sum(const history_t *h, uint32_t n_last)
{
    uint32_t n = n_last < history_len(h) ? n_last : history_len(h);
    uint32_t newest = h->total[h->t_head];
    uint32_t older  = h->total[back(h->t_head, n, HIST_N + 1u)];
    return (int32_t)(newest - older);        /* exact after a wrap: a sum of one hour fits in int32_t */
}

int16_t history_at(const history_t *h, uint32_t age)
{
    return h->sample[back(h->s_head, age + 1u, HIST_N)];
}

/* The newest n samples are one or two plain pieces of the sample array: scan each piece with a
 * simple loop (no ring arithmetic per sample). This is the only O(n) work of a report. */
static void scan(const int16_t *p, uint32_t n, int16_t *mn, int16_t *mx)
{
    int16_t lo = *mn, hi = *mx;                  /* locals stay in registers */
    for (uint32_t i = 0; i < n; i++) {
        int16_t t = p[i];
        if (t < lo) lo = t;
        if (t > hi) hi = t;
    }
    *mn = lo;
    *mx = hi;
}

void history_minmax(const history_t *h, uint32_t n_last, int16_t *mn, int16_t *mx)
{
    uint32_t n = n_last < history_len(h) ? n_last : history_len(h);
    *mn = INT16_MAX;
    *mx = INT16_MIN;
    if (n <= h->s_head) {                                    /* one piece: [s_head - n, s_head) */
        scan(&h->sample[h->s_head - n], n, mn, mx);
    } else {                                                 /* two pieces: the end, then the start */
        uint32_t tail = n - h->s_head;
        scan(&h->sample[HIST_N - tail], tail, mn, mx);
        scan(&h->sample[0], h->s_head, mn, mx);
    }
}
