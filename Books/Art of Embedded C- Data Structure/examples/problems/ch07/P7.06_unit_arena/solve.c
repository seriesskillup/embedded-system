/* P7.06 — Share a packet RAM between radio channels. Write your solution here (see README.md). */
#include "problem.h"

int arena_alloc(arena_t *a, int units, uint8_t owner) { (void)a; (void)units; (void)owner; return -2; }   /* your code */
int arena_free(arena_t *a, uint8_t owner) { (void)a; (void)owner; return -2; }
