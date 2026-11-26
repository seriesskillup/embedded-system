/* P7.07 — Is the pool still whole? (§7.4) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define POOL_BLOCKS 8u
#define POOL_BLOCK_SIZE 32u
typedef union pool_block { union pool_block *next; uint32_t data[POOL_BLOCK_SIZE / 4u]; } pool_block_t;
typedef struct { pool_block_t mem[POOL_BLOCKS]; pool_block_t *free_list; uint8_t in_use[POOL_BLOCKS]; uint16_t free_now, free_min; } pool_t;
bool pool_check(const pool_t *p);

#endif
