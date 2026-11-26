/* The critical section of bits.c on the target: save PRIMASK, disable interrupts; restore it at the end.
 * On the PC (the host harness, the check of your tasks) it stays empty. */
#ifndef BITS_CFG_H
#define BITS_CFG_H
#include <stdint.h>
#if defined(__arm__)
static inline uint32_t crit_save(void)
{
    uint32_t m; __asm volatile ("mrs %0, primask" : "=r"(m)); __asm volatile ("cpsid i" ::: "memory"); return m;
}
#define CRIT_ENTER() uint32_t crit_m_ = crit_save()
#define CRIT_EXIT()  __asm volatile ("msr primask, %0" :: "r"(crit_m_) : "memory")
#endif
#endif
