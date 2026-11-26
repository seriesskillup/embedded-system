/* Lab 10.2 (§10.3) — the stack of two walks.
 * Two trees of 255 keys: a chain (keys added in increasing order) and a balanced tree. For each one, the stack
 * that a walk uses, read with stack painting (Chapter 6), and its cycles:
 *   the recursive walk inorder_rec (contrast.c): one frame per level;   the loop tree_inorder (Listing 10.2).
 * The recursion of the chain needs about 10 KB of stack. The lab first checks that much stack is free;
 * if it is not, it skips that walk and says so (on a product, this would be a stack overflow).
 * Then your walk from the largest key down.
 */
#include <AecBench.h>
#include "bst.h"
#include "contrast.h"
#include "stack_paint.h"
#include "your_turn.h"
#include "labs.h"

#define chain g_lab_tree[0]                            /* the trees of Lab 10.1, rebuilt here */
#define bal   g_lab_tree[1]
static tkey_t out[255];

static void measure(const char *label, const tree_t *t, bool rec)
{
    uint32_t used, mn, mx, md = 0;
    uint32_t paint = lab_free_stack();
    paint = (paint > 1024u) ? paint - 768u : 0u;       /* leave room for the interrupts */
    if (paint > 14000u) paint = 14000u;
    if (rec && 48u * 260u > paint) {
        bench_print(label); bench_print("SKIPPED: needs about "); bench_print_u32(40u * 255u);
        bench_print(" bytes of stack, free "); bench_print_u32(paint); bench_println("");
        return;
    }
    __disable_irq();
    stack_paint(paint);
    if (rec) g_sink = (uint32_t)inorder_rec(t, t->root, out, 0, 1, &md);
    else     g_sink = (uint32_t)tree_inorder(t, out, 255);
    used = stack_used();
    __enable_irq();
    bench_print(label); bench_print("stack "); bench_print_u32(used); bench_print(" bytes");
    if (rec) { bench_print(", depth "); bench_print_u32(md); }
    bench_println("");
    if (rec) AEC_MEASURE(mn, mx, g_sink = (uint32_t)inorder_rec(t, t->root, out, 0, 1, &md));
    else     AEC_MEASURE(mn, mx, g_sink = (uint32_t)tree_inorder(t, out, 255));
    bench_print_row("      time                       ", mn, mx);
}

void lab_10_2(void)
{
    bench_println("Lab 10.2: the stack of two walks (255 keys)");
    tkey_t k[255];
    for (uint32_t i = 0; i < 255u; i++) k[i] = i;
    tree_init(&chain); for (uint32_t i = 0; i < 255u; i++) (void)bst_insert(&chain, k[i]);
    bst_build_balanced(&bal, k, 255u);
    bench_print("  free stack now: "); bench_print_u32(lab_free_stack()); bench_println(" bytes");
    measure("  chain,    recursive: ", &chain, true);
    measure("  chain,    loop:      ", &chain, false);
    measure("  balanced, recursive: ", &bal, true);
    measure("  balanced, loop:      ", &bal, false);

    bench_println("Your turn: the largest key first (the first 8 keys of the balanced tree)");
    size_t n = yt_inorder_desc(&bal, out, 255);
    bench_print("  "); bench_print_u32((uint32_t)n); bench_print(" keys:");
    for (size_t i = 0; i < 8u && i < n; i++) { bench_print(" "); bench_print_u32(out[i]); }
    bench_println("   (want 255 keys: 254 253 252 ...)");
}
