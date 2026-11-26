/* P3.09 — sample answer. Try the problem first! */
#include "../P3.09_seg7/problem.h"

static const uint8_t seg_table[16] = {        /* bit 0 = a ... bit 6 = g */
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07,  /* 0 1 2 3 4 5 6 7 */
    0x7F, 0x6F, 0x77, 0x7C, 0x39, 0x5E, 0x79, 0x71,  /* 8 9 A b C d E F */
};

uint8_t seg7(uint8_t digit)
{
    return seg_table[digit & 0x0Fu];             /* one load from flash */
}

void seg7_show(uint16_t v, uint8_t out[4])
{
    for (int k = 0; k < 4; k++) out[k] = seg7((uint8_t)((v >> (12 - 4 * k)) & 0x0Fu));
}
