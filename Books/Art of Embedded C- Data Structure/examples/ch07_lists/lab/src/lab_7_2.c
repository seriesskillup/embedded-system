/* Lab 7.2 (§7.3) — where is the link? The offset of the link member and the size of the struct,
 * as the compiler places them on this MCU. Then your walk of a second list through the same soil nodes.
 */
#include <stddef.h>
#include <AecBench.h>
#include "lists.h"
#include "your_turn.h"

typedef struct { uint32_t deadline; uint8_t id; uint8_t extra; link_t link; } timer_u8_t;
typedef struct { uint32_t deadline; uint8_t id; uint32_t extra; link_t link; } timer_u32_t;

static void row(const char *name, uint32_t off, uint32_t size)
{
    bench_print(name);  bench_print("offset of link ");  bench_print_u32(off);
    bench_print(", size ");  bench_print_u32(size);  bench_println(" bytes");
}

void lab_7_2(void)
{
    bench_println("Lab 7.2: offsetof and sizeof on the Cortex-M0+ (pointers are 4 bytes)");
    row("  soft_timer_t (Listing 7.2)     ", (uint32_t)offsetof(soft_timer_t, link), (uint32_t)sizeof(soft_timer_t));
    row("  + uint8_t  after id            ", (uint32_t)offsetof(timer_u8_t, link),   (uint32_t)sizeof(timer_u8_t));
    row("  + uint32_t after id            ", (uint32_t)offsetof(timer_u32_t, link),  (uint32_t)sizeof(timer_u32_t));
    row("  gnode_t: heard_link            ", (uint32_t)offsetof(gnode_t, heard_link), (uint32_t)sizeof(gnode_t));
    row("  gnode_t: dry_link              ", (uint32_t)offsetof(gnode_t, dry_link), (uint32_t)sizeof(gnode_t));

    bench_println("Your turn: 4 soil nodes in the heard list; nodes 2 and 4 also in the dry list");
    static gnode_t v[4];
    static link_t heard_head, dry_head;
    heard_head.next = NULL;  dry_head.next = NULL;
    for (int i = 3; i >= 0; i--) {                        /* push at the front: the list is 1, 2, 3, 4 */
        v[i].id = (uint8_t)(i + 1);  v[i].last_ms = 100u * (uint32_t)(i + 1);
        v[i].heard_link.next = heard_head.next;  heard_head.next = &v[i].heard_link;
    }
    v[3].dry_link.next = NULL;          v[1].dry_link.next = &v[3].dry_link;
    dry_head.next = &v[1].dry_link;                       /* dry list: node 2, then node 4 */
    uint8_t ids[8];
    size_t n = dry_ids_mine(&dry_head, ids, 8);
    bench_print("  dry_ids_mine: ");
    for (size_t k = 0; k < n; k++) { bench_print_u32(ids[k]);  bench_print(" "); }
    bench_println(n == 2u && ids[0] == 2u && ids[1] == 4u ? "  correct (2 4)" : "  WRONG: should be 2 4");
}
