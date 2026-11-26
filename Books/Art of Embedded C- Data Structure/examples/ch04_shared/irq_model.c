/* Chapter 4 — host only: the model of one core with one interrupt (see irq_model.h). */
#include "irq_model.h"

irq_model_t g_irq;

void irq_model_reset(void (*isr)(void), uint32_t first, uint32_t every)
{
    g_irq.isr = isr; g_irq.point = 0; g_irq.first = first; g_irq.every = every;
    g_irq.fired = 0; g_irq.primask = 0; g_irq.pending = false; g_irq.in_isr = false;
}

static void run_isr(void)
{
    g_irq.in_isr = true; g_irq.fired++;
    g_irq.isr();
    g_irq.in_isr = false;
}

void irq_point(void)
{
    if (g_irq.in_isr || g_irq.isr == 0 || g_irq.first == 0u) return;
    g_irq.point++;
    bool due = g_irq.point == g_irq.first ||
               (g_irq.every != 0u && g_irq.point > g_irq.first && (g_irq.point - g_irq.first) % g_irq.every == 0u);
    if (!due) return;
    if (g_irq.primask) g_irq.pending = true;    /* the NVIC keeps it pending */
    else run_isr();
}

void irq_unmasked(void)
{
    if (g_irq.pending && !g_irq.in_isr) { g_irq.pending = false; run_isr(); }
}
