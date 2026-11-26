/* Chapter 12 labs — your turn. Write your code in these functions; the labs call them (menu 1 ... 3).
 * The guidelines are in the Lab Manual, Chapter 12. Check them on the PC first: pc/check_your_turn.c. */
#include "your_turn.h"

uint32_t oneway_mine(const mesh_t *m, uint8_t v)
{
    (void)m; (void)v;
    return 0u;                               /* your code */
}

uint32_t group_of_mine(uf_t *u, uint8_t v)
{
    (void)u;
    return BIT(v);                           /* your code */
}

uint8_t tree_depth_mine(const uint8_t parent[MESH_N])
{
    (void)parent;
    return 0u;                               /* your code */
}
