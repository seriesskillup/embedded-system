/* P4.03 — Read the 64-bit byte total (§4.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* rd(): read one shared 32-bit word. The test may run the interrupt inside rd(), before the load, as a real
 * interrupt may come between any two instructions. Read every shared word with rd(), once per load you mean. */
uint32_t rd(const volatile uint32_t *p);
typedef struct { volatile uint32_t lo, hi; } total64_t;
uint64_t total_read(const total64_t *t);

#endif
