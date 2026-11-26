/* P4.04 — Extend a 16-bit timer to 32 bits (§4.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* rd(): read one shared 32-bit word. The test may run the interrupt inside rd(), before the load, as a real
 * interrupt may come between any two instructions. Read every shared word with rd(), once per load you mean. */
uint32_t rd(const volatile uint32_t *p);
typedef struct { volatile uint32_t ovf; uint16_t (*cnt)(void); } tim16_t;
uint32_t us32_now(const tim16_t *t);

#endif
