/* P1.05 — Two 12-bit readings in three bytes (§1.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
size_t   pack12(const uint16_t *v, size_t n, uint8_t *out);
uint16_t unpack12(const uint8_t *in, size_t i);

#endif
