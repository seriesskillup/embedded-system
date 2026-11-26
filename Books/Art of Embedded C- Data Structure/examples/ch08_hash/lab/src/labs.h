/* Chapter 8 labs — one function per lab, one file per lab (src/lab_8_1.c ... src/lab_8_4.c). */
#ifndef LABS_H
#define LABS_H
#ifdef __cplusplus
extern "C" {
#endif
void lab_8_1(void);   /* §8.2 three ways to find the handler of a packet type */
void lab_8_2(void);   /* §8.3 four hash functions on the node IDs of one batch */
void lab_8_3(void);   /* §8.4 the node table: probes, a full table, tombstones */
void lab_8_4(void);   /* §8.5 the birthday effect: random short addresses */
#ifdef __cplusplus
}
#endif
#endif
