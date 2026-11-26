/* Chapter 4 labs — one function per lab, one file per lab (src/lab_4_1.c ... src/lab_4_4.c). */
#ifndef LABS_H
#define LABS_H
#ifdef __cplusplus
extern "C" {
#endif
void lab_4_1(void);   /* §4.2 a count with two writers, and with one */
void lab_4_2(void);   /* §4.3 a torn 64-bit read */
void lab_4_3(void);   /* §4.4 a record copied while it changes; the cost of the critical section */
void lab_4_4(void);   /* §4.5 a flag the compiler reads once; the cost of volatile; the mailbox */
#ifdef __cplusplus
}
#endif
#endif
