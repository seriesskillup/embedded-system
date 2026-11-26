/* P7.07 — sample answer. Try the problem first! */
#include "../P7.07_pool_check/problem.h"

bool pool_check(const pool_t *p)
{
    uint8_t seen[POOL_BLOCKS] = { 0 };
    uint32_t n = 0;
    uintptr_t base = (uintptr_t)p->mem;
    for (const pool_block_t *b = p->free_list; b != NULL; b = b->next) {
        uintptr_t a = (uintptr_t)b;
        if (a < base || a >= base + sizeof p->mem || (a - base) % sizeof(pool_block_t) != 0u) return false;   /* not a block start */
        size_t i = (a - base) / sizeof(pool_block_t);
        if (seen[i] || p->in_use[i]) return false;           /* twice on the list (a loop), or in use */
        seen[i] = 1u;
        if (++n > POOL_BLOCKS) return false;                 /* cannot happen after the seen test; a guard */
    }
    for (uint32_t i = 0; i < POOL_BLOCKS; i++) if (!seen[i] && !p->in_use[i]) return false;   /* free, but lost */
    return n == p->free_now;
}
