/* P8.12 — Two nodes in one home slot (§8.5) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
double   p_shared(unsigned n, unsigned m);              /* n >= 0, m >= 1 */
unsigned n_for_half(unsigned m);

#endif
