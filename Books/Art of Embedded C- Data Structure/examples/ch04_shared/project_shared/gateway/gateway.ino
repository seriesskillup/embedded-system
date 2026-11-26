/* Chapter 4 project — the gateway's shared data (reference solution), XIAO SAMD21.
 * One timer interrupt (the bench kit's TC3, every 1 ms) plays both interrupts of the gateway: it advances the
 * 64-bit uptime (the tick interrupt) and, on its schedule, "receives" a packet (the radio interrupt): 16 nodes,
 * one packet each per 5 s, 12 to 26 bytes, one in 20 with a bad CRC. Chapter 5 replaces the radio part with the
 * real receive path. The Serial Monitor (USB, 115 200 baud) shows a PKT line per packet and a REPORT every 10 s;
 * type `stat`, `clear`, `time`, `crit`, `busy <ms>` (the main loop stays away), `burst <ms>` (a packet every 1 ms).
 * No RTOS: one main loop; the logic is src/shd.c, the same C as in the host harness (../host).
 * D9 is high during each shd_poll(); D10 is high during the timer interrupt.
 */
#include <AecBench.h>
#include "src/shd.h"

extern "C" const io_t io_xiao;
static shd_t g;
#define PERIOD_MS 10000u                       /* the bench report period; 5 minutes in the field */

static uint32_t rs = 1u;                       /* the interrupt's own random numbers: only it writes rs */
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint16_t seq[16];

static void radio_packet(uint8_t node)         /* interrupt context */
{
    uint8_t p[MAIL_MAX], n = (uint8_t)(12u + rnd() % 15u);
    p[0] = n; p[1] = node; p[2] = (uint8_t)seq[node]; p[3] = (uint8_t)(seq[node] >> 8); seq[node]++;
    for (uint8_t i = 4; i < n; i++) p[i] = (uint8_t)rnd();
    shd_rx_isr(&g, p, n, rnd() % 20u != 0u);
}

static void timer_isr(void)                    /* every 1 ms: the tick, and the radio on its schedule */
{
    probe_high(PROBE_B);
    shd_tick_isr(&g);
    uint32_t t = g.time.lo;                    /* this interrupt is the only writer of time */
    if (shd_in_burst(&g)) radio_packet((uint8_t)(t & 15u));                            /* burst: every tick */
    else if (t % 312u == 0u) radio_packet((uint8_t)(t / 312u % 16u));                 /* 16 nodes in 5 s */
    probe_low(PROBE_B);
}

void setup(void)
{
    Serial.begin(115200);
    while (!Serial && millis() < 3000) { }
    shd_init(&g, &io_xiao, PERIOD_MS);
    bench_timer_start(1000u, timer_isr);
    Serial.println("shared data ready: stat, clear, time, crit, busy <ms>, burst <ms>");
}

void loop(void)
{
    probe_high(PROBE_A);
    shd_poll(&g);
    probe_low(PROBE_A);
}
