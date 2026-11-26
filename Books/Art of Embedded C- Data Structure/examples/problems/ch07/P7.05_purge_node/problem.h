/* P7.05 — Drop the queued packets of a removed node (§7.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct link { struct link *next; } link_t;
#define CONTAINER_OF(ptr, type, member) ((type *)(void *)((char *)(ptr) - offsetof(type, member)))
typedef struct { link_t head; link_t *tail; uint16_t n; } fifo_t;     /* head is a dummy link; tail = &head when empty */
typedef struct { uint32_t node_id; uint16_t seq; link_t link; } qpkt_t;
size_t purge_node(fifo_t *q, uint32_t id, qpkt_t **freed, size_t cap);

#endif
