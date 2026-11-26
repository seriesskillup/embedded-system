/* P9.03 — Is the position table right? (§9.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define IDS 32u
#define NIL8 0xFFu
typedef struct { uint32_t deadline; uint8_t id; } tmr_t;
typedef struct { tmr_t a[32]; uint8_t n; uint8_t pos[IDS]; } iheap_t;
bool iheap_valid(const iheap_t *q);
#endif
