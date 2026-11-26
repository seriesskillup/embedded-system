/* Lab 5.4 (§5.5) — ping-pong: find the processing limit.
 * The AecBench timer plays the DMA of a fast radio link: every 20 us its interrupt writes the next byte into acq[]
 * and, at the end of each half of 128 bytes (2.56 ms), calls pp_dma_half_done. The bytes are a counter, so the main
 * loop can see whether a half it processed still holds 128 consecutive values. The main loop takes each half,
 * "processes" it with a busy wait of a set time (probe A, D9, is high meanwhile), checks it, and releases it.
 * For 1.0, 2.0, 2.4 and 3.0 ms of processing, 2 s each: halves processed, overruns, damaged halves.
 * Your turn: the budget with a 30 % margin; 2 s at it.
 */
#include <AecBench.h>
#include "rings.h"
#include "your_turn.h"
#include "labs.h"

#define HALF 128u
#define BYTE_US 20u
static uint8_t acq[2u * HALF];
static pingpong_t pp;
static volatile uint16_t w;                               /* the "DMA" write position */
static volatile uint8_t value;                            /* the next byte: a counter */

static void dma_tick(void)                                /* timer interrupt, every 20 us */
{
    acq[w] = value;  value = (uint8_t)(value + 1u);
    w = (uint16_t)(w + 1u);
    if (w == HALF) pp_dma_half_done(&pp, 0u);
    else if (w == 2u * HALF) { w = 0u; pp_dma_half_done(&pp, 1u); }
}

static void run(uint32_t work_us, uint32_t run_ms)
{
    pp_init(&pp, acq, HALF);  w = 0u;  value = 0u;
    uint32_t halves = 0, damaged = 0;
    bench_timer_start(BYTE_US, dma_tick);
    uint32_t t0 = micros();
    while (micros() - t0 < run_ms * 1000u) {
        const uint8_t *d;  uint8_t h;
        if (!pp_take(&pp, &d, &h)) continue;
        probe_high(PROBE_A);
        uint32_t s = micros();
        while (micros() - s < work_us) { }                 /* the processing: a busy wait of work_us */
        probe_low(PROBE_A);
        for (uint32_t i = 1; i < HALF; i++)                /* still 128 consecutive bytes? */
            if ((uint8_t)(d[i] - d[i - 1u]) != 1u) { damaged++; break; }
        pp_release(&pp, h);                                /* a critical section inside (rings_cfg.h) */
        halves++;
    }
    bench_timer_stop();
    bench_print("  processing ");  bench_print_u32(work_us);  bench_print(" us per half: ");
    bench_print_u32(halves);  bench_print(" halves, ");  bench_print_u32(pp.overruns);  bench_print(" overruns, ");
    bench_print_u32(damaged);  bench_println(" damaged");
}

void lab_5_4(void)
{
    bench_println("Lab 5.4: ping-pong, one byte every 20 us, halves of 128 bytes (2 560 us)");
    static const uint32_t work_us[4] = { 1000u, 2000u, 2400u, 3000u };
    for (int k = 0; k < 4; k++) run(work_us[k], 2000u);

    uint32_t b = pp_budget_us_mine(HALF, BYTE_US, 30u);
    bench_print("Your turn: the budget with a 30 % margin: ");  bench_print_u32(b);  bench_println(" us; 2 s at it:");
    if (b == 0u || b >= 2560u) { bench_println("  out of range: no run (want 0 < budget < 2 560 us)"); return; }
    run(b, 2000u);
    bench_println(b == 1792u ? "  budget correct" : "  budget WRONG (want 1 792 us)");
}
