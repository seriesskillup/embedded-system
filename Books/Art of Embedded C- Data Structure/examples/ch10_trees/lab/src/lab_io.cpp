/* Chapter 10 labs — the Serial Monitor and the free stack, for the C files of the labs. */
#include <Arduino.h>
#include "labs.h"

extern "C" int lab_read_byte(uint32_t timeout_ms)
{
    uint32_t t0 = millis();
    while (Serial.available() == 0) { if (millis() - t0 >= timeout_ms) return -1; }
    return Serial.read();
}

extern "C" uint32_t lab_millis(void) { return millis(); }

extern "C" char *sbrk(int incr);                 /* the top of the heap (newlib) */
extern "C" uint32_t lab_free_stack(void)
{
    char here;
    return (uint32_t)(&here - sbrk(0));
}
