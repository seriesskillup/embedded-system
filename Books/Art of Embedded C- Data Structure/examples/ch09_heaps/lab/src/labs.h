/* Chapter 9 labs — one function per lab, one file per lab (src/lab_9_1.c ... src/lab_9_3.c). */
#ifndef LABS_H
#define LABS_H
#include <stdint.h>
#include "heap.h"
#ifdef __cplusplus
extern "C" {
#endif
void lab_9_1(void);   /* §9.2 timers under load: sorted array and heap */
void lab_9_2(void);   /* §9.3 cancel a timer: search or position table */
void lab_9_3(void);   /* §9.4 one tick of a timer wheel */
/* a small random generator, the same on the board and on the PC */
static inline uint32_t lab_rand(uint32_t *s) { *s ^= *s << 13; *s ^= *s >> 17; *s ^= *s << 5; return *s; }
#ifdef __cplusplus
}
#endif
#endif
