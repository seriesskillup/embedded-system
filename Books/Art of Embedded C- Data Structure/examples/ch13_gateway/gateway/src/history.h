/* Chapter 3 project — history: the last hour of temperatures, and running totals.
 * One sample per second. Any range of the last hour is one subtraction (prefix sums, §3.3).
 * Host-test and target. No heap: the caller owns the history_t (static, 21.6 KB).
 */
#ifndef HISTORY_H
#define HISTORY_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__has_include)
#if __has_include("history_cfg.h")
#include "history_cfg.h"                    /* Chapter 13: the gateway keeps one sample per minute (60) */
#endif
#endif
#ifndef HIST_N
#define HIST_N 3600u                         /* one hour of samples */
#endif

typedef struct {
    int16_t  sample[HIST_N];                 /* ring of samples, 0.1 degC:        7 200 bytes */
    uint32_t total[HIST_N + 1u];             /* ring of running totals:          14 404 bytes */
    uint32_t count;                          /* samples added so far; never reset             */
    uint16_t s_head;                         /* slot of the next sample                       */
    uint16_t t_head;                         /* slot of the newest total                      */
} history_t;

void     history_init(history_t *h, uint32_t start_total);   /* start_total: 0, or near 2^32 for the wrap test */
void     history_add(history_t *h, int16_t t_dC);
uint32_t history_len(const history_t *h);                     /* samples you can ask for: at most HIST_N */
int32_t  history_sum(const history_t *h, uint32_t n_last);    /* sum of the newest n_last samples (clamped) */
int16_t  history_at(const history_t *h, uint32_t age);        /* age 0 = the newest sample */
void     history_minmax(const history_t *h, uint32_t n_last, int16_t *mn, int16_t *mx);  /* one scan */

#ifdef __cplusplus
}
#endif
#endif
