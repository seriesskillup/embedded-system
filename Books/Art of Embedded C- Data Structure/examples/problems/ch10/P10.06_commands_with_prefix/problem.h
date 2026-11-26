/* P10.06 — The commands with a prefix, in order (§10.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

size_t with_prefix(const char *const *cmds, size_t n, const char *prefix, const char **out, size_t cap);

#endif
