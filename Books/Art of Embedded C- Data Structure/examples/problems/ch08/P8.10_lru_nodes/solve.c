/* P8.10 — Keep the 8 most recent nodes. Write your solution here (see README.md). */
#include "problem.h"

void lru_init(void) { }   /* your code */
bool lru_get(uint32_t id, uint16_t *value) { (void)id; *value = 0; return true; }
void lru_put(uint32_t id, uint16_t value) { (void)id; (void)value; }
