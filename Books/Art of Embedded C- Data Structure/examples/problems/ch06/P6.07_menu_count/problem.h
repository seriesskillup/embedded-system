/* P6.07 — Count the items of the settings tree (§6.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stddef.h>

typedef struct item {
    const struct item *child;   /* first sub-item, or NULL */
    const struct item *next;    /* next item on the same level, or NULL */
} item_t;

size_t menu_count(const item_t *m);

#endif
