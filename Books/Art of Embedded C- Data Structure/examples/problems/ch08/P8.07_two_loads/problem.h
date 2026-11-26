/* P8.07 — Two loads for one spare output (§8.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool two_loads(const uint16_t *ma, size_t n, uint16_t budget, size_t *i, size_t *j);   /* n <= 256 */

#endif
