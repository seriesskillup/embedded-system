/* Chapter 10 labs — one function per lab, one file per lab (src/lab_10_1.c ... src/lab_10_3.c). */
#ifndef LABS_H
#define LABS_H
#include <stdint.h>
#include "bst.h"
#ifdef __cplusplus
extern "C" {
#endif
void lab_10_1(void);   /* §10.2 the height of real trees */
void lab_10_2(void);   /* §10.3 the stack of two walks */
void lab_10_3(void);   /* §10.4 a console with short forms */
/* three trees of 255 nodes (2 KB each), shared by Labs 10.1 and 10.2 to save SRAM (lab_10_1.c) */
extern tree_t g_lab_tree[3];
/* lab_io.cpp */
int      lab_read_byte(uint32_t timeout_ms);   /* one byte from the Serial Monitor; -1 after timeout_ms */
uint32_t lab_millis(void);
uint32_t lab_free_stack(void);                 /* bytes between the top of the heap and the stack pointer */
/* a small random generator, the same on the board and on the PC */
static inline uint32_t lab_rand(uint32_t *s) { *s ^= *s << 13; *s ^= *s >> 17; *s ^= *s << 5; return *s; }
#ifdef __cplusplus
}
#endif
#endif
