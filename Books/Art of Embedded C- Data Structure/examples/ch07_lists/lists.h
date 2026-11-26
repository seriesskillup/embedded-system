/* Chapter 7 — Linked Lists and Memory Pools. Portable C17, no heap.
 * §7.2 singly linked lists (reverse, merge with a dummy head, middle, cycle test);
 * §7.3 intrusive lists: a link inside the object, CONTAINER_OF, the timer list sorted by deadline, a FIFO queue;
 * §7.4 a fixed-block memory pool with a double-free check and a low-water mark; §7.4.1 a chain of blocks. */
#ifndef LISTS_H
#define LISTS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* A sketch can size the pool with its own "lists_cfg.h" next to this file (the project does). */
#if defined(__has_include)
#if __has_include("lists_cfg.h")
#include "lists_cfg.h"
#endif
#endif

/* §7.2 a singly linked list of nodes with a key */
typedef struct node { int32_t key; struct node *next; } node_t;
node_t *list_reverse(node_t *head);
node_t *list_merge(node_t *a, node_t *b);     /* both sorted by key, ascending; equal keys keep their order */
node_t *list_middle(node_t *head);            /* the second of the two middles for an even length */
bool    list_has_cycle(const node_t *head);

/* §7.3 intrusive lists: the link lives inside the object */
typedef struct link { struct link *next; } link_t;
#define CONTAINER_OF(ptr, type, member) ((type *)(void *)((char *)(ptr) - offsetof(type, member)))

/* the gateway's software timers, sorted by deadline (wrap-safe) */
typedef struct { uint32_t deadline; uint8_t id; link_t link; } soft_timer_t;    /* 12 bytes on the M0+ */
void          timer_insert(link_t *head, soft_timer_t *t);   /* head is a dummy link; keep the order */
bool          timer_cancel(link_t *head, soft_timer_t *t);   /* unlink t; false if t is not in the list */
soft_timer_t *timer_pop_due(link_t *head, uint32_t now);     /* the first timer, if its deadline has come */

/* a FIFO queue of intrusive links: push at the tail, pop at the head, both O(1) */
typedef struct { link_t head; link_t *tail; uint16_t n, max; } fifo_t;
void    fifo_init(fifo_t *q);
void    fifo_push(fifo_t *q, link_t *l);
link_t *fifo_pop(fifo_t *q);                  /* NULL when empty */

/* §7.4 a fixed-block memory pool */
#ifndef POOL_BLOCKS
#define POOL_BLOCKS 8u
#endif
#ifndef POOL_BLOCK_SIZE
#define POOL_BLOCK_SIZE 32u                   /* bytes; a multiple of 4 and at least 8 */
#endif
typedef union pool_block {
    union pool_block *next;                   /* used while the block is free   */
    uint32_t data[POOL_BLOCK_SIZE / 4u];      /* used while the block is in use */
} pool_block_t;
typedef struct {
    pool_block_t mem[POOL_BLOCKS];
    pool_block_t *free_list;
    uint8_t  in_use[POOL_BLOCKS];             /* 1 = allocated; catches a double free */
    uint16_t free_now, free_min;              /* free_min = the lowest free count seen: the low-water mark */
} pool_t;
void  pool_init(pool_t *p);
void *pool_alloc(pool_t *p);                  /* NULL when empty */
bool  pool_free(pool_t *p, void *blk);        /* false for a foreign pointer or a double free */

/* §7.4.1 a packet larger than one block: a chain of blocks of the same pool. While a block is in the chain,
 * its first word is the link to the next block, so it carries POOL_BLOCK_SIZE - 4 = 28 bytes on a 32-bit MCU. */
typedef struct chunk { struct chunk *next; uint8_t data[POOL_BLOCK_SIZE - sizeof(void *)]; } chunk_t;
#define CHUNK_DATA (POOL_BLOCK_SIZE - sizeof(void *))
chunk_t *chain_alloc(pool_t *p, const uint8_t *src, size_t len);   /* all blocks or none */
void     chain_read(const chunk_t *c, uint8_t *dst, size_t len);
void     chain_free(pool_t *p, chunk_t *c);
#endif
