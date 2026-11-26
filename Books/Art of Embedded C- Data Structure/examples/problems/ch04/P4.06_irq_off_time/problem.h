/* P4.06 — The longest time with interrupts off (§4.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum { EV_ENTER, EV_EXIT } crit_ev_t;
typedef struct { crit_ev_t kind; uint32_t cycle; } trace_t;
uint32_t longest_off(const trace_t *ev, int n, uint32_t *worst_latency);

#endif
