/* Chapter 3 — the float formula, for the contrast in §3.4 only.
 * On an MCU without an FPU this links software floating point and logf (about 4.9 KB).
 * Same circuit and model as gen_ntc_table.py. Target (and host).
 */
#include <math.h>
#include <stdint.h>
#include "ntc_float.h"

int16_t ntc_float_dC(uint16_t v)            /* v must be 1..4094 */
{
    float r = 10000.0f * (4095.0f - (float)v) / (float)v;          /* NTC resistance */
    float t = 1.0f / (1.0f / 298.15f + logf(r / 10000.0f) / 3950.0f);   /* kelvin         */
    return (int16_t)lrintf((t - 273.15f) * 10.0f);                       /* 0.1 degC       */
}
