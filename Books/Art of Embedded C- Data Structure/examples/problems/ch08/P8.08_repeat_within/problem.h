/* P8.08 — A repeat within the last k packets (§8.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool repeat_within(const uint32_t *id, size_t n, size_t k);   /* k <= 32 */

#endif
