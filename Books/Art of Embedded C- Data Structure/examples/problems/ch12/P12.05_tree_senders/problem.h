/* P12.05 — Who forwards the broadcast? (§12.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
uint32_t senders(const uint8_t *parent, uint8_t n, uint8_t *deepest);

#endif
