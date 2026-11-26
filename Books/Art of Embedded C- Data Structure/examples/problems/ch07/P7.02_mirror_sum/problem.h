/* P7.02 — The largest sum of mirror strain gauges (§7.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct node { int32_t key; struct node *next; } node_t;
int32_t mirror_max(node_t *head);

#endif
