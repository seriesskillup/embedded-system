/* Chapter 4 — the three tools of shared data, on the target and on the PC.
 *   CRIT_ENTER() / CRIT_EXIT()  a critical section: save PRIMASK, disable interrupts; restore the saved PRIMASK (§4.4)
 *   COMPILER_BARRIER()          the compiler may not move memory accesses across it; no instruction (§4.5)
 *   PREEMPT()                   a point between two instructions where a test may fire the interrupt (§4.2)
 * On the target, PREEMPT() is empty. On the PC, irq_model.c plays one core with one interrupt: the interrupt
 * fires at a chosen PREEMPT() point, or waits while PRIMASK is set and fires at CRIT_EXIT, as the NVIC does. */
#ifndef SHARED_CFG_H
#define SHARED_CFG_H
#include <stdint.h>

#define COMPILER_BARRIER() __asm volatile ("" ::: "memory")

#if defined(__arm__)
static inline uint32_t crit_save(void)
{
    uint32_t m;
    __asm volatile ("mrs %0, primask" : "=r"(m));
    __asm volatile ("cpsid i" ::: "memory");
    return m;
}
static inline void crit_restore(uint32_t m) { __asm volatile ("msr primask, %0" :: "r"(m) : "memory"); }
#define PREEMPT() ((void)0)
#else
#include "irq_model.h"
static inline uint32_t crit_save(void) { uint32_t m = g_irq.primask; g_irq.primask = 1u; COMPILER_BARRIER(); return m; }
static inline void crit_restore(uint32_t m) { COMPILER_BARRIER(); g_irq.primask = m; if (m == 0u) irq_unmasked(); }
#define PREEMPT() irq_point()
#endif

#define CRIT_ENTER() uint32_t crit_m_ = crit_save()
#define CRIT_EXIT()  crit_restore(crit_m_)
#endif
