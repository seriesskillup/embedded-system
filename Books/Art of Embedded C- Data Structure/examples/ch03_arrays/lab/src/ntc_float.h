/* Chapter 3 — the float formula, for the contrast in §3.4 and Lab 3.3 only. */
#ifndef NTC_FLOAT_H
#define NTC_FLOAT_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
int16_t ntc_float_dC(uint16_t v);      /* v 1..4094 -> 0.1 degC, with logf */
#ifdef __cplusplus
}
#endif
#endif
