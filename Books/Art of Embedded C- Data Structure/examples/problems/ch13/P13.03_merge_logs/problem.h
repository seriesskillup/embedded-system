/* P13.03 — One log from two: merge by time (§13.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { uint32_t t_ms; uint8_t kind; uint16_t arg; } logline_t;
size_t merge_logs(const logline_t *a, size_t na, const logline_t *b, size_t nb, logline_t *out);

#endif
