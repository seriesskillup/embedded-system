/* P4.07 — Hand over a pair of readings (§4.5) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define COMPILER_BARRIER() __asm volatile ("" ::: "memory")
typedef struct { int16_t temp_dC; uint16_t supply_mv; volatile uint8_t full; uint32_t skipped; } pair_box_t;
bool pair_put(pair_box_t *b, int16_t t, uint16_t mv);           /* the interrupt */
bool pair_take(pair_box_t *b, int16_t *t, uint16_t *mv);        /* the main loop */

#endif
