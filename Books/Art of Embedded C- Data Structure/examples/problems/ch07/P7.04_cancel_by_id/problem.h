/* P7.04 — Cancel a timer by its id (§7.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct link { struct link *next; } link_t;
#define CONTAINER_OF(ptr, type, member) ((type *)(void *)((char *)(ptr) - offsetof(type, member)))
typedef struct { uint32_t deadline; uint8_t id; link_t link; } valve_timer_t;
valve_timer_t *cancel_by_id(link_t *head, uint8_t id);

#endif
