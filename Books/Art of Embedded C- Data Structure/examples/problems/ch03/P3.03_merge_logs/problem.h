/* P3.03 — Merge two sorted logs in place (§3.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stddef.h>
#include <stdint.h>

void merge_logs(uint32_t *a, size_t na, const uint32_t *b, size_t nb);

#endif
