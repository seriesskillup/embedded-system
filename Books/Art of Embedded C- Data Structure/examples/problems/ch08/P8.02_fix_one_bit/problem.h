/* P8.02 — Repair one flipped bit (§8.1.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint16_t crc16(const uint8_t *d, size_t n);   /* given: CRC-16/CCITT-FALSE */
int fix_one_bit(uint8_t *p, size_t len);      /* -1: good; bit number: repaired; -2: not one bit */

#endif
