/* P3.09 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    static const uint8_t want[16] = { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x77, 0x7C, 0x39, 0x5E, 0x79, 0x71 };
    for (uint8_t d = 0; d < 16; d++) CHECK(seg7(d) == want[d]);
    uint8_t out[4];
    seg7_show(0x2A0Fu, out); CHECK(out[0] == 0x5B && out[1] == 0x77 && out[2] == 0x3F && out[3] == 0x71);
    for (uint32_t v = 0; v <= 0xFFFFu; v += 97u) { seg7_show((uint16_t)v, out); for (int k = 0; k < 4; k++) CHECK(out[k] == want[(v >> (12 - 4 * k)) & 0xFu]); }
    return check_report("P3.09");
}
