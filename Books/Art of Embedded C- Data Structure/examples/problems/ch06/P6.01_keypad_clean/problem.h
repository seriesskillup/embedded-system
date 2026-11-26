/* P6.01 — Remove the deleted keys (§6.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

size_t keypad_clean(const char *keys, char *out, size_t cap);

#endif
