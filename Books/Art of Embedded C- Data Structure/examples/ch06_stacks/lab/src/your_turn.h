/* Chapter 6 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "stacks.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lab 6.1: undo AND redo of one setting: a new set clears the redo stack */
#define UR_N 8
typedef struct { int16_t value; int16_t undo[UR_N], redo[UR_N]; uint8_t nu, nr; } ur_t;   /* start: nu = nr = 0 */
void ur_set_mine(ur_t *u, int16_t v);          /* push the old value on undo (forget the oldest when full); clear redo */
bool ur_undo_mine(ur_t *u);                    /* false when there is nothing to undo */
bool ur_redo_mine(ur_t *u);                    /* false when there is nothing to redo */

/* Lab 6.2: the waits with no stack: scan backward and jump along wait[] (the whole log must be there) */
void next_wetter_back_mine(const uint16_t *x, uint16_t n, uint16_t *wait);

/* Lab 6.3: the depth of a tree (the root is 0) with an explicit stack of MENU_STACK_MAX; -1 if deeper */
int menu_depth_mine(const menu_t *root);

#ifdef __cplusplus
}
#endif
#endif
