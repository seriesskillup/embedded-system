/* Lab 6.1 (§6.2) — the undo stack: refuse when full, or forget the oldest.
 * Part a: 11 changes, then undo as far as it goes: which changes come back with each policy.
 * Part b: the cycles of one push + pop for the plain array stack and for the stack on a ring.
 * Your turn: undo and redo of one setting.
 */
#include <AecBench.h>
#include "stacks.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

void lab_6_1(void)
{
    bench_println("Lab 6.1a: 11 changes of alarm.level (21 ... 31), then undo until empty");
    static undo_fixed_t f;  static undo_stack_t u;  undo_t e;
    f.top = 0;  f.refused = 0;  undo_init(&u);
    for (int v = 21; v <= 31; v++) { undo_t c = { 3u, (int16_t)(v - 1) }; (void)undo_fixed_push(&f, c); undo_push(&u, c); }
    bench_print("  refuse when full: undoes ");
    int n = 0; while (undo_fixed_pop(&f, &e)) { if (n++ == 0) { bench_print("back to "); bench_print_i32(e.old); bench_print(" first, "); } }
    bench_print_u32((uint32_t)n);  bench_print(" steps; refused ");  bench_print_u32(f.refused);  bench_println("");
    bench_print("  forget the oldest: undoes ");
    n = 0; while (undo_pop(&u, &e)) { if (n++ == 0) { bench_print("back to "); bench_print_i32(e.old); bench_print(" first, "); } }
    bench_print_u32((uint32_t)n);  bench_print(" steps; forgotten ");  bench_print_u32(u.forgotten);  bench_println("");

    bench_println("Lab 6.1b: one push + one pop (cycles)");
    static uint16_t sb[8];  static stack16_t s = { sb, 8, 0 };  uint16_t v;
    BENCH("  stack16 (array)          ", { (void)stk_push(&s, 7u); (void)stk_pop(&s, &v); });
    BENCH("  undo stack (on a ring)   ", { undo_push(&u, (undo_t){ 1u, 7 }); (void)undo_pop(&u, &e); });

    bench_println("Your turn: undo and redo");
    static ur_t r;  r.value = 20;  r.nu = r.nr = 0;
    ur_set_mine(&r, 22);  ur_set_mine(&r, 25);  ur_set_mine(&r, 30);
    int ok = ur_undo_mine(&r) && r.value == 25 && ur_undo_mine(&r) && r.value == 22;
    ok = ok && ur_redo_mine(&r) && r.value == 25 && ur_redo_mine(&r) && r.value == 30 && !ur_redo_mine(&r);
    ok = ok && ur_undo_mine(&r) && r.value == 25;
    ur_set_mine(&r, 40);                                    /* a new change: no redo any more */
    ok = ok && r.value == 40 && !ur_redo_mine(&r) && ur_undo_mine(&r) && r.value == 25;
    for (int k = 0; k < 20; k++) ur_set_mine(&r, (int16_t)k);
    int steps = 0; while (ur_undo_mine(&r)) steps++;
    ok = ok && steps == UR_N && r.value == 11;
    bench_println(ok ? "  undo, redo, a new change clears redo, 8 steps kept: correct"
                     : "  WRONG (want: 25, 22, redo 25, 30; a new set clears redo; 8 undo steps)");
}
