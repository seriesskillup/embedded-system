/* P8.09 — The longest run of received sequence numbers (§8.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t longest_run(const uint16_t *seq, size_t n);   /* n <= 1000 */

#endif
