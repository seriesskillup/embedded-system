/* P8.01 — CRC-32 for a firmware image (§8.1.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t crc32(const uint8_t *d, size_t n);

#endif
