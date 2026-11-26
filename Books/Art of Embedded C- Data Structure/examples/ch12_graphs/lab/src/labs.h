/* Chapter 12 labs — one function per lab, one file per lab (src/lab_12_1.c ... src/lab_12_3.c). */
#ifndef LABS_H
#define LABS_H
#ifdef __cplusplus
extern "C" {
#endif
void lab_12_1(void);   /* §12.2 the mesh in bits, in bytes, in rows; a walk over IDs */
void lab_12_2(void);   /* §12.3 groups that join: union-find against a walk; balance */
void lab_12_3(void);   /* §12.4 flooding, the tree of fewest hops, the tree of least cost */
#ifdef __cplusplus
}
#endif
#endif
