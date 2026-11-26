/* Chapter 2 project — the port on the XIAO SAMD21 (see io.h): millis(), Serial1 (the radio module),
 * Serial (USB: the console and the lines), the user LED. The UART interrupt and its ring belong to the
 * Arduino core (Chapter 5 builds the receive path); this port takes the bytes with Serial1.read(). */
#include <Arduino.h>
#include "nodes.h"

static uint32_t x_now(void) { return millis(); }
static int      x_radio(void) { return Serial1.available() ? Serial1.read() : -1; }
static int      x_console(void) { return Serial.available() ? Serial.read() : -1; }
static void     x_put(const char *s) { Serial.println(s); }
static void     x_led(bool on) { digitalWrite(LED_BUILTIN, on ? LOW : HIGH); }   /* the XIAO's user LED is on when LOW */

extern "C" const io_t io_xiao = { x_now, x_radio, x_console, x_put, x_led };
