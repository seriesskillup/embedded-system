/* Chapter 12 project — the port on the XIAO SAMD21 (see io.h): millis() and Serial (USB). */
#include <Arduino.h>
#include "mesh.h"

static uint32_t x_now(void) { return millis(); }
static int      x_console(void) { return Serial.available() ? Serial.read() : -1; }
static void     x_put(const char *s) { Serial.println(s); }

extern "C" const io_t io_xiao = { x_now, x_console, x_put };
