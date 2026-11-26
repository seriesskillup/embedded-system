/* P7.03 — Find where a corrupted timer list loops (§7.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct node { int32_t key; struct node *next; } node_t;
node_t *loop_start(node_t *head);

#endif
