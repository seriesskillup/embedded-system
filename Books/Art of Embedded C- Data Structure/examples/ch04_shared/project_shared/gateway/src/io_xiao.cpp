/* Chapter 4 project — the port on the XIAO SAMD21 (see io.h): a cycle count from SysTick, Serial (USB),
 * and a busy wait for the slow work. */
#include <Arduino.h>
#include "shd.h"

static uint32_t x_cycles(void)                 /* SysTick counts down 48 000 cycles per ms; make it count up */
{
    uint32_t ms, v;
    do { ms = millis(); v = *(volatile uint32_t *)0xE000E018u; } while (ms != millis());
    return ms * 48000u + (47999u - v);
}
static int  x_console(void) { return Serial.available() ? Serial.read() : -1; }
static void x_put(const char *s) { Serial.println(s); }
static void x_busy(uint32_t ms) { uint32_t t0 = micros(); while (micros() - t0 < ms * 1000u) { } }   /* interrupts go on */

extern "C" const io_t io_xiao = { x_cycles, x_console, x_put, x_busy };
