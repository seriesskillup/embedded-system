/* Chapter 7 labs — YOUR TURN.
 * This is the only file you change for the lab tasks. Each function starts as a simple version,
 * so the sketch builds and runs as it is. The menu measures your version next to the others.
 * Sample answers, with the reason for each result: the Lab Manual of Chapter 7
 * (Rev-0/Lab-Manual/ch-7_lab-manual.md).
 * No board yet? pc/check_your_turn.c checks on the PC that your functions give the right results.
 */
#include "your_turn.h"

/* ---- Lab 7.1, your turn: a doubly linked timer list ---- */
void dtimer_init_mine(dlink_t *head)
{
    head->next = head->prev = head;
}

void dtimer_insert_mine(dlink_t *head, dtimer_t *t)
{
    (void)head; (void)t;                         /* replace this */
}

void dtimer_cancel_mine(dtimer_t *t)
{
    (void)t;                                     /* replace this */
}

/* ---- Lab 7.2, your turn: walk the dry list of the soil nodes ---- */
size_t dry_ids_mine(const link_t *dry_head, uint8_t *ids, size_t cap)
{
    (void)dry_head; (void)ids; (void)cap;
    return 0u;                                   /* replace this */
}

/* ---- Lab 7.3, your turn: two pools, 16 and 64 bytes ---- */
void pools2_init_mine(void)
{
}

void *pools2_alloc_mine(size_t size)
{
    (void)size;
    return NULL;                                 /* replace this */
}

bool pools2_free_mine(void *blk)
{
    (void)blk;
    return false;                                /* replace this */
}
