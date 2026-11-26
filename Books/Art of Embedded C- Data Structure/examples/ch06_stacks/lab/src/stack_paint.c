/* Chapter 6 — stack painting (see stack_paint.h). Target only (Cortex-M). */
#include "stack_paint.h"

uint32_t *g_paint_top, *g_paint_bottom;

uint32_t stack_used(void)
{
    const uint32_t *p = g_paint_bottom;
    while (p < g_paint_top && *p == STACK_PAINT_WORD) p++;   /* the lowest word that was written */
    return (uint32_t)((g_paint_top - p) * 4);
}
