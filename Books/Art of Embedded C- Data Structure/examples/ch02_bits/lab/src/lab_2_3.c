/* Lab 2.3 (§2.4) — a lost event, caught.
 * The timer interrupt posts event 0 every 37 us and counts its posts. The main loop handles event 2 (posted by
 * itself) and event 0. Part a clears event 2 with a read-modify-write: some posts of event 0 vanish. Part b
 * takes all events at once in a short critical section: none vanish. 2 s each.
 * Your turn: take only some events, atomically.
 */
#include <AecBench.h>
#include "bits.h"
#include "your_turn.h"
#include "labs.h"

static volatile uint32_t flags, posts;
static void isr(void) { if (!(flags & 1u)) posts++; ev_post_isr(&flags, 1u << 0); }   /* a post that sets a new event */

static void run(int mode)
{
    flags = 0u; posts = 0u;
    uint32_t handled = 0, t0 = millis();
    bench_timer_start(37u, isr);
    while (millis() - t0 < 2000u) {
        ev_post(&flags, 1u << 2);
        if (mode == 0) {
            uint32_t f = flags;
            if (f & (1u << 2)) flags &= ~(1u << 2);           /* weak: read-modify-write, an interrupt can cut it */
            if (f & 1u) { flags &= ~1u; handled++; }
        } else if (mode == 1) {
            uint32_t f = ev_take_all(&flags);
            if (f & 1u) handled++;
        } else {
            (void)ev_take_some_mine(&flags, 1u << 2);         /* your function: take event 2 only */
            if (ev_take_some_mine(&flags, 1u) & 1u) handled++;
        }
    }
    bench_timer_stop();
    if (flags & 1u) handled++;                                /* one may still be pending */
    bench_print(mode == 0 ? "  read-modify-write:  " : mode == 1 ? "  take all at once:   " : "  yours (take some):  ");
    bench_print_u32(posts); bench_print(" events posted, "); bench_print_u32(handled); bench_print(" handled, ");
    bench_print_u32(posts - handled); bench_println(" lost");
}

void lab_2_3(void)
{
    bench_println("Lab 2.3: events posted by an interrupt every 37 us, 2 s each");
    run(0); run(1); run(2);
}
