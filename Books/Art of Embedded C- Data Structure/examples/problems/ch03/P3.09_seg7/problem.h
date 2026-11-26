/* P3.09 — A 4-digit 7-segment display (§3.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdint.h>

uint8_t seg7(uint8_t digit);                 /* digit 0..15 */
void    seg7_show(uint16_t v, uint8_t out[4]);

#endif
