/* P7.06 — Share a packet RAM between radio channels (§7.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint8_t owner[64]; } arena_t;   /* start with all 0 */
int arena_alloc(arena_t *a, int units, uint8_t owner);
int arena_free(arena_t *a, uint8_t owner);

#endif
