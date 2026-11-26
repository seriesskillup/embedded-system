/* P8.02 — sample answer. Try the problem first! */
#include <string.h>
#include "../P8.02_fix_one_bit/problem.h"

uint16_t crc16(const uint8_t *d, size_t n)
{
    uint16_t c = 0xFFFFu;
    for (size_t i = 0; i < n; i++) { c ^= (uint16_t)(d[i] << 8); for (int b = 0; b < 8; b++) c = (c & 0x8000u) ? (uint16_t)((c << 1) ^ 0x1021u) : (uint16_t)(c << 1); }
    return c;
}
static bool ok(const uint8_t *p, size_t len)
{
    uint16_t c = crc16(p, len - 2u);
    return p[len - 2u] == (uint8_t)(c >> 8) && p[len - 1u] == (uint8_t)c;
}

int fix_one_bit(uint8_t *p, size_t len)
{
    if (ok(p, len)) return -1;
    for (size_t b = 0; b < len * 8u; b++) {                /* try each bit: O(len^2), fine for short packets */
        p[b / 8u] ^= (uint8_t)(1u << (b % 8u));
        if (ok(p, len)) return (int)b;
        p[b / 8u] ^= (uint8_t)(1u << (b % 8u));
    }
    return -2;
}
