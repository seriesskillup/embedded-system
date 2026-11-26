/* P10.05 — Complete a command (§10.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

size_t complete(const char *const *cmds, size_t n, const char *in, char *out);   /* out: at least 16 bytes */

#endif
