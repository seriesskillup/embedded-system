/* P13.02 — How long may the main loop be away? (§13.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
uint32_t longest_pass_us(uint32_t ring_n, uint32_t byte_us, uint32_t isr_us);
bool fits(const uint32_t *parts_us, size_t n, uint32_t ring_n, uint32_t byte_us, uint32_t isr_us);

#endif
