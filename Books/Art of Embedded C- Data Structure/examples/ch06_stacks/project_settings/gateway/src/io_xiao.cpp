/* Chapter 6 project — the port on the XIAO SAMD21 (see io.h): millis(), Serial (USB), the user LED, the reference
 * sensor on A0 (a potentiometer on the bench), and stack painting for the whole main stack.
 * Painting: at start-up, io_paint() fills the free RAM between the end of the static data (plus 1 KB for the
 * heap, which the Arduino core may use) and the current stack pointer (less 64 bytes) with 0xA5A5A5A5. The
 * deepest stack seen so far is the distance from the top of RAM to the lowest word that is no longer paint. */
#include <Arduino.h>
#include "cfg.h"

extern "C" char __bss_end__;                                 /* from the SAMD core's linker script */
static uint32_t *paint_lo, *paint_hi;

extern "C" void io_paint(void)
{
    uint32_t *sp; __asm volatile ("mov %0, sp" : "=r" (sp));
    paint_lo = (uint32_t *)(((uintptr_t)&__bss_end__ + 1024u + 3u) & ~(uintptr_t)3u);
    paint_hi = sp - 16;
    for (volatile uint32_t *p = paint_lo; p < paint_hi; p++) *p = 0xA5A5A5A5u;
}

static uint32_t x_stack_used(void)
{
    const uint32_t *p = paint_lo;
    while (p < paint_hi && *p == 0xA5A5A5A5u) p++;
    return (uint32_t)(0x20008000u - (uintptr_t)p);           /* the top of the SAMD21's 32 KB of SRAM */
}
static uint32_t x_now(void) { return millis(); }
static int      x_console(void) { return Serial.available() ? Serial.read() : -1; }
static void     x_put(const char *s) { Serial.println(s); }
static void     x_led(bool on) { digitalWrite(LED_BUILTIN, on ? LOW : HIGH); }   /* the XIAO's user LED is on when LOW */
static uint16_t x_moisture(void) { return (uint16_t)analogRead(A0); }           /* 12-bit: analogReadResolution(12) */

extern "C" const io_t io_xiao = { x_now, x_console, x_put, x_led, x_moisture, x_stack_used };
