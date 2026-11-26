/* Chapter 7 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "lists.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lab 7.1: a doubly linked timer list: cancel in O(1), with no search */
typedef struct dlink { struct dlink *next, *prev; } dlink_t;
typedef struct { uint32_t deadline; uint8_t id; dlink_t link; } dtimer_t;
void     dtimer_init_mine(dlink_t *head);                       /* an empty circular list: head.next = head.prev = head */
void     dtimer_insert_mine(dlink_t *head, dtimer_t *t);        /* sorted by deadline, wrap-safe */
void     dtimer_cancel_mine(dtimer_t *t);                       /* O(1): needs no head and no search */

/* Lab 7.2: one soil node in two lists at once: "heard this hour" and "dry" */
typedef struct { uint32_t last_ms; uint8_t id; link_t heard_link; link_t dry_link; } gnode_t;
size_t   dry_ids_mine(const link_t *dry_head, uint8_t *ids, size_t cap);       /* the ids, in list order */

/* Lab 7.3: two pools, 16-byte and 64-byte blocks: serve each request from the smallest pool that fits */
void     pools2_init_mine(void);
void    *pools2_alloc_mine(size_t size);                        /* 1..16 B: small pool; 17..64 B: large pool; NULL if its pool is empty or size > 64 */
bool     pools2_free_mine(void *blk);                           /* false for a foreign pointer or a double free */

#ifdef __cplusplus
}
#endif
#endif
