/* Chapter 3 project — the gateway's box thermometer with interval statistics (reference solution).
 * Board: Seeed Studio XIAO SAMD21 (MCU SAMD21G18A, core Cortex-M0+, 48 MHz). No extra library.
 *
 * Wiring (Figure 1.2 of the book): 3.3 V - NTC 10 k (B 3950) - A0 - 10 k - GND. Push button from D1 to GND.
 * Probe pin D9: high during the processing of each second; D10: high while a report is computed.
 * Once per second: read A0 16 times, average, convert (table + interpolation), store.
 * Button: print the report (now; average, minimum and maximum of 1 min, 10 min, 1 h).
 */
#include "src/history.h"
#include "src/report.h"
#include "src/stats.h"
#include "src/arrays.h"

static history_t hist;                       /* 21.6 KB, static: the linker counts it */
static uint32_t  out_of_range_s;
static uint32_t  last_tick_ms, last_report_us;
static int       last_button = HIGH;

static void print_line(const char *line) { Serial.println(line); }

static uint16_t read_code(void)              /* 16 readings, averaged: sum >> 4 */
{
    uint32_t sum = 0;
    for (int i = 0; i < 16; i++) sum += (uint32_t)analogRead(A0);
    return (uint16_t)(sum >> 4);
}

void setup(void)
{
    Serial.begin(115200);
    analogReadResolution(12);                /* 0..4095, as the table */
    pinMode(1, INPUT_PULLUP);
    pinMode(9, OUTPUT);
    pinMode(10, OUTPUT);
    history_init(&hist, 0u);
    last_tick_ms = millis();
}

void loop(void)
{
    if ((uint32_t)(millis() - last_tick_ms) >= 1000u) {      /* wrap-safe interval (Chapter 5) */
        last_tick_ms += 1000u;
        digitalWrite(9, HIGH);
        ntc_status st;
        int16_t t = ntc_to_dC(read_code(), &st);
        if (st != NTC_OK) out_of_range_s++;                  /* clamped value is stored */
        history_add(&hist, t);
        digitalWrite(9, LOW);
    }

    int b = digitalRead(1);
    if (b == LOW && last_button == HIGH) {                   /* pressed: a falling edge */
        uint32_t t0 = micros();
        digitalWrite(10, HIGH);
        stats_t s;                                           /* the computing part only */
        stats_last(&hist, HIST_N, &s);
        digitalWrite(10, LOW);
        last_report_us = micros() - t0;
        report_print(&hist, out_of_range_s, print_line);
        Serial.print("report computed in ");
        Serial.print(last_report_us);
        Serial.println(" us (last hour: avg, min, max)");
        delay(50);                                           /* simple debounce */
    }
    last_button = b;
}
