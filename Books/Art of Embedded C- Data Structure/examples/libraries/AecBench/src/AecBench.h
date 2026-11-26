/* AecBench — the bench kit for the labs of "Art of Embedded C".
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz).
 * Usable from C files (.c) and from the sketch (.ino).
 *
 *   BENCH("label", code)          run 'code' 100 times; print min and max cycles
 *                                 (the measurement overhead is already subtracted)
 *   AEC_MEASURE(mn, mx, code)     the same, without printing
 *   probe_high(PROBE_A)           one store: pin D9 (PROBE_A) or D10 (PROBE_B) high or low
 *   bench_timer_start(us, fn)     call fn() from a timer interrupt every 'us' microseconds (1..1365)
 *   bench_print(...)              print text and numbers on the Serial Monitor
 *   bench_begin(), bench_menu()   used by lab.ino only
 *
 * Cycle counts come from SysTick (Chapter 1, §1.1.6 and §1.7). They are valid for a
 * section shorter than one SysTick period (1 ms = 48 000 cycles). For longer code use micros().
 * Install: copy the folder AecBench into <sketchbook>/libraries, then restart the Arduino IDE.
 * The timer uses TC3 and its interrupt handler: do not use TC3 in a sketch that uses this kit.
 */
#ifndef AEC_BENCH_H
#define AEC_BENCH_H

#include <Arduino.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- SysTick: counts down once per CPU cycle, reloads every 1 ms (Arduino core) ---- */
#define AEC_SYST_CSR (*(volatile uint32_t *)0xE000E010u)
#define AEC_SYST_RVR (*(volatile uint32_t *)0xE000E014u)
#define AEC_SYST_CVR (*(volatile uint32_t *)0xE000E018u)

static inline uint32_t systick_now(void) { return AEC_SYST_CVR; }

static inline uint32_t systick_cycles(uint32_t t0, uint32_t t1)   /* t0 read first, t1 later */
{
    uint32_t period = (AEC_SYST_RVR & 0x00FFFFFFu) + 1u;
    return (t0 >= t1) ? (t0 - t1) : (t0 + period - t1);
}

/* ---- probe pins: one store to a SET or CLEAR register (atomic, see §2.5) ---- */
enum { PROBE_A = 0, PROBE_B = 1 };                 /* PROBE_A = D9, PROBE_B = D10 */
extern volatile uint32_t *aec_probe_set[2], *aec_probe_clr[2];
extern uint32_t aec_probe_mask[2];
static inline void probe_high(int p) { *aec_probe_set[p] = aec_probe_mask[p]; }
static inline void probe_low(int p)  { *aec_probe_clr[p] = aec_probe_mask[p]; }

/* ---- measuring ---- */
extern uint32_t aec_overhead;                      /* cycles of an empty measured section */
extern volatile uint32_t g_sink;                   /* store results here: the compiler keeps the code */

#define AEC_RUNS 100

/* Run CODE AEC_RUNS times; set mn and mx (cycles, overhead subtracted). Probe A is high during CODE. */
#define AEC_MEASURE(mn, mx, CODE) do {                                   \
    (mn) = UINT32_MAX; (mx) = 0u;                                        \
    for (int aec_r = 0; aec_r < AEC_RUNS; aec_r++) {                     \
        probe_high(PROBE_A);                                             \
        uint32_t aec_t0 = systick_now();                                 \
        CODE;                                                            \
        uint32_t aec_dt = systick_cycles(aec_t0, systick_now());         \
        probe_low(PROBE_A);                                              \
        aec_dt = (aec_dt > aec_overhead) ? aec_dt - aec_overhead : 0u;   \
        if (aec_dt < (mn)) (mn) = aec_dt;                                \
        if (aec_dt > (mx)) (mx) = aec_dt;                                \
    }                                                                    \
} while (0)

/* Measure and print one line:  label   min ...  max ...  cycles */
#define BENCH(label, CODE) do {                                          \
    uint32_t aec_mn, aec_mx;                                             \
    AEC_MEASURE(aec_mn, aec_mx, CODE);                                   \
    bench_print_row(label, aec_mn, aec_mx);                              \
} while (0)

/* ---- a periodic timer interrupt (TC3) ---- */
void bench_timer_start(uint32_t period_us, void (*on_tick)(void));
void bench_timer_stop(void);

/* ---- printing on the Serial Monitor ---- */
void bench_print(const char *text);
void bench_println(const char *text);
void bench_print_u32(uint32_t value);
void bench_print_i32(int32_t value);
void bench_print_hex(uint32_t value);              /* 0x prefix, 8 digits */
void bench_print_row(const char *label, uint32_t mn, uint32_t mx);

/* ---- used by lab.ino ---- */
void bench_begin(const char *title);
int  bench_menu(const char *const titles[], int n);
void bench_line(void);

#ifdef __cplusplus
}
#endif
#endif
