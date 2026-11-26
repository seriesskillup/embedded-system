/* P8.10 — Keep the 8 most recent nodes (§8.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define LRU_CAP 8
void lru_init(void);
bool lru_get(uint32_t id, uint16_t *value);
void lru_put(uint32_t id, uint16_t value);

#endif
