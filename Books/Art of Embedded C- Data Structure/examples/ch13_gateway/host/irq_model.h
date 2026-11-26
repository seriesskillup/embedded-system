/* Chapter 4 — host only: a model of one core with one interrupt, for testing shared data on the PC (§4.2).
 * The code under test calls PREEMPT() between its loads and stores. The model counts these points and runs the
 * interrupt function at point `first`, then every `every` points (0: once). If PRIMASK is set at that moment, the
 * interrupt is pending and runs when the critical section ends, exactly once, as on the Cortex-M. */
#ifndef IRQ_MODEL_H
#define IRQ_MODEL_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {
    void   (*isr)(void);
    uint32_t point;            /* PREEMPT() points passed so far */
    uint32_t first, every;     /* when the interrupt fires */
    uint32_t fired;            /* how many times it ran */
    uint32_t primask;          /* 1: interrupts disabled (inside a critical section) */
    bool     pending;          /* it came while disabled */
    bool     in_isr;           /* the interrupt cannot interrupt itself */
} irq_model_t;
extern irq_model_t g_irq;
void irq_model_reset(void (*isr)(void), uint32_t first, uint32_t every);   /* first = 0: never */
void irq_point(void);
void irq_unmasked(void);
#endif
