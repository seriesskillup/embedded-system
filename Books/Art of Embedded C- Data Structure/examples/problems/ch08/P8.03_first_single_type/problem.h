/* P8.03 — The first packet type seen only once (§8.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

int first_single(const uint8_t *t, size_t n);      /* index, or -1 */

#endif
