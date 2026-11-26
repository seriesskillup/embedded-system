/* Chapter 3 project — stats: average, minimum and maximum of the newest samples. */
#ifndef STATS_H
#define STATS_H
#include "history.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t n;                              /* samples used: fewer than asked in the first hour */
    int16_t  avg, min, max;                  /* 0.1 degC; avg rounded to the nearest value */
} stats_t;

void stats_last(const history_t *h, uint32_t n_last, stats_t *s);   /* avg O(1); min, max O(n) */

#ifdef __cplusplus
}
#endif
#endif
