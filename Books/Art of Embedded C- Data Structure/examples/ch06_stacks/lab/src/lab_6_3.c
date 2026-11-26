/* Lab 6.3 (§6.4) — a tree that is too deep: the recursive walk and menu_walk on chains of 12 and 100 items
 * (each item is the only child of the one before). Stack by stack painting (stack_paint.h), interrupts off.
 * Your turn: the depth of a tree with an explicit stack.
 */
#include <AecBench.h>
#include "stacks.h"
#include "contrast.h"
#include "stack_paint.h"
#include "your_turn.h"
#include "labs.h"

static menu_t chain[100];
static volatile int s_visits;
static void count_visit(const menu_t *m, const menu_t *const *path, int depth, void *ctx) { (void)m; (void)path; (void)depth; (void)ctx; s_visits++; }

static void make_chain(int n)
{
    for (int i = 0; i < n; i++) { chain[i].name = "item"; chain[i].child = (i + 1 < n) ? &chain[i + 1] : NULL; chain[i].next = NULL; chain[i].id = -1; }
}

static void row(int n)
{
    int maxd = 0;
    make_chain(n);
    uint32_t pm = __get_PRIMASK();
    __disable_irq();
    stack_paint(6144u);
    menu_walk_rec(&chain[0], 0, count_visit, NULL, &maxd);
    uint32_t s_rec = stack_used();
    stack_paint(6144u);
    bool ok = menu_walk(&chain[0], count_visit, NULL);
    uint32_t s_walk = stack_used();
    __set_PRIMASK(pm);
    bench_print("  chain of ");            bench_print_u32((uint32_t)n);
    bench_print(":\trecursive walk ");     bench_print_u32(s_rec);   bench_print(" bytes");
    bench_print("\tmenu_walk ");           bench_print_u32(s_walk);  bench_print(" bytes, returns ");
    bench_println(ok ? "true" : "false");
}

void lab_6_3(void)
{
    bench_println("Lab 6.3: stack used by the two walks (bytes, stack painting)");
    row(12);
    row(100);
    bench_println("Your turn: menu_depth_mine");
    static const menu_t a2 = { "A2", NULL, NULL, 2 };
    static const menu_t a1 = { "A1", NULL, &a2, 1 };
    static const menu_t b  = { "B", NULL, NULL, 3 };
    static const menu_t a  = { "A", &a1, &b, -1 };
    static const menu_t root = { "Root", &a, NULL, -1 };
    int d1 = menu_depth_mine(&root);
    make_chain(9);  int d2 = menu_depth_mine(&chain[0]);
    make_chain(12); int d3 = menu_depth_mine(&chain[0]);
    bench_print("  small tree ");  bench_print_i32(d1);  bench_print(" (want 2), chain of 9 ");  bench_print_i32(d2);
    bench_print(" (want 8), chain of 12 ");  bench_print_i32(d3);  bench_println(" (want -1)");
    bench_println(d1 == 2 && d2 == 8 && d3 == -1 ? "  correct" : "  WRONG");
}
