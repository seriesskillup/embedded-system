/* P9.06 — A wheel of wheels (§9.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { uint32_t end; uint8_t id, next; } hentry_t;
typedef struct { hentry_t e[32]; uint8_t fine[8], coarse[8], free_head; uint32_t now; } hwheel_t;
void   hw_init(hwheel_t *w);
bool   hw_add(hwheel_t *w, uint32_t delay, uint8_t id);      /* 1 <= delay <= 63 */
size_t hw_tick(hwheel_t *w, uint8_t *fired, size_t cap);
#endif
