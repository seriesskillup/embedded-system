/* Chapter 11 labs — one function per lab, one file per lab (src/lab_11_1.c, src/lab_11_2.c). */
#ifndef LABS_H
#define LABS_H
#include <stdint.h>
#include "stats.h"
#ifdef __cplusplus
extern "C" {
#endif
void lab_11_1(void);   /* §11.2 a live percentile */
void lab_11_2(void);   /* §11.3 the driest reading of the last hour */
/* a small random generator, the same on the board and on the PC */
static inline uint32_t lab_rand(uint32_t *s) { *s ^= *s << 13; *s ^= *s >> 17; *s ^= *s << 5; return *s; }
#ifdef __cplusplus
}
#endif
#endif
