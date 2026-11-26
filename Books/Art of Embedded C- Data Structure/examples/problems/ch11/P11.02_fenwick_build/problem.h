/* P11.02 — Build the tree from a histogram in O(n) (§11.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define FB_N 64u
void fen_build(uint32_t t[FB_N + 1u], const uint32_t count[FB_N]);

#endif
