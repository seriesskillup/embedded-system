/* P3.01 — Compact the active channel list (§3.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stddef.h>
#include <stdint.h>

size_t compact_nonzero(uint8_t *ch, size_t n);

#endif
