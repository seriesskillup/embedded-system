/* Chapter 13 — the field gateway, put together (reference solution), XIAO SAMD21.
 * Bench (Figure 13.6): pc/field.py plays the radio module and 16 soil nodes, with their mesh reports ('N'); its
 * packets reach Serial1 (D7 = RX) through a USB-to-serial adapter at 115 200 baud. The Serial Monitor (USB,
 * 115 200 baud) is the technician's console: heard, hold, list, log [rx], mesh [...], node, remove, save, set,
 * show, spell, stat, status, temp, time, timers, undo, and their short forms.
 * Sensors: the reference soil sensor on A0 (Chapter 6), the NTC divider in the box on A1 (Chapter 3).
 * Two interrupts: the 1 ms SysTick (its hook counts the 64-bit uptime) and the radio's receive interrupt, played
 * on the bench by the bench kit's timer every 87 us, which takes one byte from Serial1 (as in Chapter 5).
 * D9 is high during each pass of the main loop. No RTOS, no malloc; the logic is src/gw.c, as in ../host.
 */
#include <AecBench.h>
#include "src/gw.h"

extern "C" const io_t io_xiao;
static gw_t gw;
static bool started;
#define MINUTE_MS 1000u                        /* on the bench one second stands for one minute; 60000u in the field */
#define PROBE_PIN 9

extern "C" int sysTickHook(void)               /* the core's SysTick handler calls this every 1 ms: interrupt context */
{
    if (started) gw_isr_tick(&gw);
    return 0;
}

static void radio_isr(void)                    /* interrupt context: one byte per 87 us at most, as the UART delivers */
{
    int c = Serial1.read();
    if (c >= 0) gw_isr_radio_byte(&gw, (uint8_t)c);
}

void setup(void)
{
    Serial.begin(115200);
    Serial1.begin(115200);
    pinMode(PROBE_PIN, OUTPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    analogReadResolution(12);
    while (!Serial && millis() < 3000) { }
    int copy = gw_init(&gw, &io_xiao, MINUTE_MS);
    started = true;
    bench_timer_start(87u, radio_isr);
    Serial.println(copy < 0 ? "CFG none: empty node list" : (copy == 0 ? "CFG copy A" : "CFG copy B"));
    Serial.println("gateway ready: heard hold list log mesh node remove save set show spell stat status temp time timers undo");
}

void loop(void)
{
    digitalWrite(PROBE_PIN, HIGH);
    while (Serial.available()) gw_console_char(&gw, (char)Serial.read());
    gw_poll(&gw);
    digitalWrite(PROBE_PIN, LOW);
}
