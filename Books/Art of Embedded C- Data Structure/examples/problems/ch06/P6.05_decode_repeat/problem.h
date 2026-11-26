/* P6.05 — Expand a blink pattern command (§6.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stddef.h>
#include <stdint.h>

#define DECODE_DEPTH 8

int32_t decode_repeat(const char *cmd, char *out, size_t cap);

#endif
