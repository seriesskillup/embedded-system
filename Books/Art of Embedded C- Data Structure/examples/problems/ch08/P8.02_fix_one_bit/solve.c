/* P8.02 — Repair one flipped bit. Write your solution here (see README.md). */
#include "problem.h"

uint16_t crc16(const uint8_t *d, size_t n)
{
    uint16_t c = 0xFFFFu;
    for (size_t i = 0; i < n; i++) { c ^= (uint16_t)(d[i] << 8); for (int b = 0; b < 8; b++) c = (c & 0x8000u) ? (uint16_t)((c << 1) ^ 0x1021u) : (uint16_t)(c << 1); }
    return c;
}
int fix_one_bit(uint8_t *p, size_t len) { (void)p; (void)len; return -3; }   /* your code */
