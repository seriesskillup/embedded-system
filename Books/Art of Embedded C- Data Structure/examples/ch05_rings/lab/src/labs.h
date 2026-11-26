/* Chapter 5 labs — one function per lab, one file per lab (src/lab_5_1.c ... src/lab_5_4.c). */
#ifndef LABS_H
#define LABS_H
#ifdef __cplusplus
extern "C" {
#endif
void lab_5_1(void);   /* §5.2 a ring fed by a real interrupt */
void lab_5_2(void);   /* §5.3 the event log: drop or overwrite, and the critical section */
void lab_5_3(void);   /* §5.4 the price of order: a compiler barrier against release and acquire */
void lab_5_4(void);   /* §5.5 ping-pong: find the processing limit */
#ifdef __cplusplus
}
#endif
#endif
