/* Chapter 5 project — the port on the XIAO SAMD21 (see io.h): millis(), Serial (USB: the console and the lines),
 * the user LED, and a busy wait for the slow work. */
#include <Arduino.h>
#include "rxp.h"

static uint32_t x_now(void) { return millis(); }
static int      x_console(void) { return Serial.available() ? Serial.read() : -1; }
static void     x_put(const char *s) { Serial.println(s); }
static void     x_led(bool on) { digitalWrite(LED_BUILTIN, on ? LOW : HIGH); }   /* the XIAO's user LED is on when LOW */
static void     x_busy(uint32_t ms) { uint32_t t0 = micros(); while (micros() - t0 < ms * 1000u) { } }   /* interrupts go on */

extern "C" const io_t io_xiao = { x_now, x_console, x_put, x_led, x_busy };
