/* Lab 7.1 (§7.2) — 32 timers of the gateway: a sorted array against a linked list.
 * 32 inserts with deadlines from a fixed seed, then 16 cancels. Each row: the whole job, and the
 * slowest single operation, in cycles (min and max over 100 runs). Then your doubly linked list.
 */
#include <AecBench.h>
#include "lists.h"
#include "contrast.h"
#include "your_turn.h"

#define T 32
static uint32_t dl[T];
static tarr_t arr;
static soft_timer_t st[T];
static link_t head;
static dtimer_t dt[T];
static dlink_t dhead;

static void make_deadlines(void)
{
    uint32_t s = 7u;
    for (int i = 0; i < T; i++) { s = s * 1103515245u + 12345u; dl[i] = 1000u + (s >> 20); }
}

typedef void (*job_fn)(uint32_t *slowest);
static uint32_t now(void) { return systick_now(); }

/* one job: build (not measured), then the measured operations; returns total, sets slowest */
static void measure(const char *label, void (*build)(void), job_fn job)
{
    uint32_t mn = UINT32_MAX, mx = 0, slow_max = 0;
    for (int run = 0; run < AEC_RUNS; run++) {
        build();
        uint32_t slowest = 0, t0 = now();
        job(&slowest);
        uint32_t d = systick_cycles(t0, now());
        if (d < mn) mn = d;
        if (d > mx) mx = d;
        if (slowest > slow_max) slow_max = slowest;
    }
    bench_print_row(label, mn, mx);
    bench_print("      slowest single operation: ");  bench_print_u32(slow_max);  bench_println(" cycles");
}

#define TIMED(slowest, OP) do { uint32_t a0 = now(); OP; uint32_t a1 = systick_cycles(a0, now()); \
                                if (a1 > *(slowest)) *(slowest) = a1; } while (0)

static void empty_arr(void)  { arr.n = 0; }
static void full_arr(void)   { uint32_t m = 0; arr.n = 0; for (int i = 0; i < T; i++) tarr_insert(&arr, dl[i], &m); }
static void arr_insert(uint32_t *sl) { uint32_t m = 0; for (int i = 0; i < T; i++) TIMED(sl, tarr_insert(&arr, dl[i], &m)); }
static void arr_cancel(uint32_t *sl) { uint32_t m = 0; for (int i = 0; i < T; i += 2) TIMED(sl, (void)tarr_cancel(&arr, dl[i], &m)); }

static void empty_list(void) { head.next = NULL; for (int i = 0; i < T; i++) { st[i].deadline = dl[i]; st[i].id = (uint8_t)i; } }
static void full_list(void)  { empty_list(); for (int i = 0; i < T; i++) timer_insert(&head, &st[i]); }
static void list_insert(uint32_t *sl) { for (int i = 0; i < T; i++) TIMED(sl, timer_insert(&head, &st[i])); }
static void list_cancel(uint32_t *sl) { for (int i = 0; i < T; i += 2) TIMED(sl, (void)timer_cancel(&head, &st[i])); }

static void empty_dlist(void) { dtimer_init_mine(&dhead); for (int i = 0; i < T; i++) { dt[i].deadline = dl[i]; dt[i].id = (uint8_t)i; } }
static void full_dlist(void)  { empty_dlist(); for (int i = 0; i < T; i++) dtimer_insert_mine(&dhead, &dt[i]); }
static void dlist_insert(uint32_t *sl) { for (int i = 0; i < T; i++) TIMED(sl, dtimer_insert_mine(&dhead, &dt[i])); }
static void dlist_cancel(uint32_t *sl) { for (int i = 0; i < T; i += 2) TIMED(sl, dtimer_cancel_mine(&dt[i])); }

void lab_7_1(void)
{
    make_deadlines();
    bench_println("Lab 7.1: 32 timers, 32 inserts then 16 cancels (cycles)");
    measure("  sorted array: 32 inserts   ", empty_arr, arr_insert);
    measure("  sorted array: 16 cancels   ", full_arr, arr_cancel);
    measure("  linked list:  32 inserts   ", empty_list, list_insert);
    measure("  linked list:  16 cancels   ", full_list, list_cancel);
    bench_print("  RAM for 32 timers: array ");  bench_print_u32((uint32_t)(T * sizeof(uint32_t)));
    bench_print(" B of deadlines; list ");       bench_print_u32((uint32_t)(T * sizeof(soft_timer_t)));
    bench_println(" B of timer structs (deadline, id, link)");
    bench_println("Your turn: a doubly linked list (cancel with no search)");
    measure("  your list:    32 inserts   ", empty_dlist, dlist_insert);
    measure("  your list:    16 cancels   ", full_dlist, dlist_cancel);
}
