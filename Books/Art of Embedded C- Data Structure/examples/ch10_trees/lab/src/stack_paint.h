/* Chapter 4 — stack painting: measure how much stack a call uses. Target only (Cortex-M).
 *   stack_paint(2048);  f();  used = stack_used();
 * stack_paint() fills the free stack below the current stack pointer with 0xA5A5A5A5 ("paint").
 * After the call, the lowest word that is no longer paint shows how deep the stack went.
 * stack_paint() is inline, so it paints from the stack pointer of the function that calls it:
 * the next call starts its frame at exactly that address, and stack_used() gives its bytes.
 * Run the measured call with interrupts disabled, or an interrupt frame can be counted too.
 */
#ifndef STACK_PAINT_H
#define STACK_PAINT_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define STACK_PAINT_WORD 0xA5A5A5A5u
extern uint32_t *g_paint_top, *g_paint_bottom;      /* the painted region: [bottom, top) */

static inline __attribute__((always_inline)) void stack_paint(uint32_t bytes)
{
    uint32_t *sp;
    __asm volatile ("mov %0, sp" : "=r" (sp));       /* the stack pointer, here and now */
    g_paint_top = sp;                                 /* the stack below sp is free     */
    g_paint_bottom = sp - bytes / 4u;
    for (volatile uint32_t *p = g_paint_bottom; p < g_paint_top; p++) *p = STACK_PAINT_WORD;
}

uint32_t stack_used(void);              /* bytes of the painted region that were written  */

#ifdef __cplusplus
}
#endif
#endif
