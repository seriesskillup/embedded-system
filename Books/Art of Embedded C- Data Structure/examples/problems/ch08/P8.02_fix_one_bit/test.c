/* P8.02 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    uint32_t r = 2u;
    for (int trial = 0; trial < 300; trial++) {
        uint8_t p[64], good[64]; size_t len = 4u + (size_t)(trial % 61);
        for (size_t i = 0; i + 2 < len; i++) { r = r * 1664525u + 1013904223u; p[i] = (uint8_t)(r >> 24); }
        uint16_t c = crc16(p, len - 2); p[len - 2] = (uint8_t)(c >> 8); p[len - 1] = (uint8_t)c;
        memcpy(good, p, len);
        CHECK(fix_one_bit(p, len) == -1);
        int bit = (int)((r >> 8) % (len * 8u));
        p[bit / 8] ^= (uint8_t)(1u << (bit % 8));
        CHECK(fix_one_bit(p, len) == bit);
        CHECK(memcmp(p, good, len) == 0);
        if (len <= 17) {                                   /* two flipped bits: not one bit */
            p[0] ^= 0x01u; p[1] ^= 0x01u;
            uint8_t before[64]; memcpy(before, p, len);
            CHECK(fix_one_bit(p, len) == -2 && memcmp(p, before, len) == 0);
        }
    }
    return check_report("P8.02");
}
