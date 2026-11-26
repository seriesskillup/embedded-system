/* P9.01 — The three weakest radio links (§9.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t id; int16_t rssi; } pkt_t;     /* one packet: the node ID and its signal strength (dBm) */

size_t weakest3(const pkt_t *p, size_t n, pkt_t *out);   /* the 3 lowest RSSI, weakest first; returns min(n, 3) */

#endif
