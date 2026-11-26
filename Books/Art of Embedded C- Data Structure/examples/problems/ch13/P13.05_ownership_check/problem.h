/* P13.05 — Check the ownership table (§13.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
enum { CTX_MAIN = 1, CTX_TICK = 2, CTX_RADIO = 4 };
typedef struct { const char *name; uint8_t writers, readers; uint8_t bits; bool crit; } owner_row_t;
int check_owner(const owner_row_t *rows, int n);

#endif
