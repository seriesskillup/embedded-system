/* P7.01 — Split a packet list into two channels (§7.2) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct node { int32_t key; struct node *next; } node_t;
node_t *list_split_ab(node_t *head);

#endif
