/* P9.02 — Merge the logs of k nodes (§9.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t t; uint8_t node; uint16_t value; } rec_t;

size_t merge_logs(const rec_t *const *logs, const size_t *len, size_t k, rec_t *out);   /* k <= 16 */

#endif
