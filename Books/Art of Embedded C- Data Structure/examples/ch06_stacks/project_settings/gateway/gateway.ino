/* Chapter 6 project — the gateway's settings console and its dry-spell watch (reference solution), XIAO SAMD21.
 * Bench (Figure 1.2 of the book): a 10 kOhm potentiometer between 3V3 and GND, its wiper on A0, plays the gateway's own
 * reference soil sensor: turn it down slowly for a dry spell, up for rain. One reading per minute; on the bench,
 * one second stands for one minute. The Serial Monitor (USB, 115 200 baud) takes `show`, `set <path> <value>`,
 * `undo`, `spell` and `stat`, and prints a SPELL line when a wetter reading ends a dry spell of at least
 * alarm.spell minutes. The user LED blinks once a second. D9 is high during each cfg_poll().
 * No RTOS: one main loop; the logic is src/cfg.c, the same C as in the host harness (../host).
 */
#include <Arduino.h>
#include "src/cfg.h"

extern "C" const io_t io_xiao;
extern "C" void io_paint(void);
static cfg_t g;
#define MINUTE_MS 1000u                        /* on the bench one second stands for one minute; 60000u in the field */
#define PROBE_PIN 9

void setup(void)
{
    io_paint();                                /* first: the whole free stack is painted */
    Serial.begin(115200);
    analogReadResolution(12);
    pinMode(PROBE_PIN, OUTPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    while (!Serial && millis() < 3000) { }
    cfg_init(&g, &io_xiao, MINUTE_MS);
    Serial.println("settings ready: show, set <path> <value>, undo, spell, stat");
}

void loop(void)
{
    digitalWrite(PROBE_PIN, HIGH);
    cfg_poll(&g);
    digitalWrite(PROBE_PIN, LOW);
}
