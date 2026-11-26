/* Chapter 6 — Stacks. Portable C17, no heap.
 * §6.2 the stack in an array (push, pop, full, empty), and the undo stack that forgets its oldest entry;
 * §6.3 the monotonic stack: for every reading, the first wetter reading after it (the dry spell);
 * §6.4 a tree walked with an explicit stack of fixed size instead of recursion. */
#ifndef STACKS_H
#define STACKS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* §6.2 a stack of uint16_t in an array: push = write, then top++; pop = --top, then read */
typedef struct { uint16_t *buf; uint16_t cap, top; } stack16_t;
static inline bool stk_push(stack16_t *s, uint16_t v) { if (s->top == s->cap) return false; s->buf[s->top++] = v; return true; }
static inline bool stk_pop(stack16_t *s, uint16_t *v)  { if (s->top == 0u) return false; *v = s->buf[--s->top]; return true; }

/* §6.2 the undo stack of the settings: 8 entries; when full, a push forgets the OLDEST entry (a stack on a ring) */
#define UNDO_N 8u                                         /* a power of 2 */
typedef struct { uint8_t id; int16_t old; } undo_t;       /* which setting, and its value before the change */
typedef struct { undo_t buf[UNDO_N]; uint32_t top, bottom; uint32_t forgotten; } undo_stack_t;
void undo_init(undo_stack_t *u);
void undo_push(undo_stack_t *u, undo_t e);                /* never fails: forgets the oldest when full */
bool undo_pop(undo_stack_t *u, undo_t *e);                /* the newest; false when empty */
static inline uint32_t undo_count(const undo_stack_t *u) { return u->top - u->bottom; }

/* §6.3 the monotonic stack: wait[i] = readings until the first one wetter than x[i] (0 = none came) */
void next_wetter(const uint16_t *x, uint16_t n, uint16_t *wait, uint16_t *scratch);  /* scratch: n entries */
void next_wetter_back(const uint16_t *x, uint16_t n, uint16_t *wait);                /* no stack: backward jumps */

/* §6.4 a tree in flash: first child and next sibling; a setting (leaf) has id >= 0 */
typedef struct menu {
    const char *name;
    const struct menu *child;                             /* first child, or NULL */
    const struct menu *next;                              /* next item on the same level, or NULL */
    int8_t id;                                            /* the setting of a leaf; -1 for a group */
} menu_t;
#define MENU_STACK_MAX 8
/* visit every item, depth first; path[0..depth-1] are its ancestors (the explicit stack itself) */
typedef void (*menu_visit_t)(const menu_t *m, const menu_t *const *path, int depth, void *ctx);
bool menu_walk(const menu_t *root, menu_visit_t visit, void *ctx);   /* false: deeper than MENU_STACK_MAX */
const menu_t *menu_find(const menu_t *root, const char *path);       /* "alarm.level": no stack needed */

#ifdef __cplusplus
}
#endif
#endif
