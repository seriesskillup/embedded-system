/* AecBench — see AecBench.h */
#include "AecBench.h"

volatile uint32_t *aec_probe_set[2], *aec_probe_clr[2];
uint32_t aec_probe_mask[2];
uint32_t aec_overhead;
volatile uint32_t g_sink;

/* ------------------------------------------------------------------ probe pins */
static void probe_init(int p, int arduino_pin)
{
    pinMode(arduino_pin, OUTPUT);
    const PinDescription &d = g_APinDescription[arduino_pin];
    aec_probe_set[p]  = &PORT->Group[d.ulPort].OUTSET.reg;
    aec_probe_clr[p]  = &PORT->Group[d.ulPort].OUTCLR.reg;
    aec_probe_mask[p] = 1ul << d.ulPin;
    probe_low(p);
}

/* ------------------------------------------------------------------ timer TC3 */
static void (*volatile aec_on_tick)(void);

static void tc3_sync(void) { while (TC3->COUNT16.STATUS.bit.SYNCBUSY) { } }

void bench_timer_start(uint32_t period_us, void (*on_tick)(void))
{
    uint32_t top = period_us * 48u - 1u;           /* 48 MHz, no prescaler */
    if (top > 0xFFFFu) top = 0xFFFFu;              /* at most 1365 us */
    aec_on_tick = on_tick;
    GCLK->CLKCTRL.reg = GCLK_CLKCTRL_CLKEN | GCLK_CLKCTRL_GEN_GCLK0 | GCLK_CLKCTRL_ID_TCC2_TC3;
    while (GCLK->STATUS.bit.SYNCBUSY) { }
    TC3->COUNT16.CTRLA.reg &= ~TC_CTRLA_ENABLE;
    tc3_sync();
    TC3->COUNT16.CTRLA.reg = TC_CTRLA_MODE_COUNT16 | TC_CTRLA_WAVEGEN_MFRQ | TC_CTRLA_PRESCALER_DIV1;
    TC3->COUNT16.CC[0].reg = (uint16_t)top;
    tc3_sync();
    TC3->COUNT16.INTENSET.reg = TC_INTENSET_MC0;
    NVIC_EnableIRQ(TC3_IRQn);
    TC3->COUNT16.CTRLA.reg |= TC_CTRLA_ENABLE;
    tc3_sync();
}

void bench_timer_stop(void)
{
    TC3->COUNT16.CTRLA.reg &= ~TC_CTRLA_ENABLE;
    tc3_sync();
    NVIC_DisableIRQ(TC3_IRQn);
    aec_on_tick = nullptr;
}

extern "C" void TC3_Handler(void)
{
    TC3->COUNT16.INTFLAG.reg = TC_INTFLAG_MC0;     /* clear the interrupt flag */
    if (aec_on_tick) aec_on_tick();
}

/* ------------------------------------------------------------------ printing */
void bench_print(const char *text)    { Serial.print(text); }
void bench_println(const char *text)  { Serial.println(text); }
void bench_print_u32(uint32_t value)  { Serial.print(value); }
void bench_print_i32(int32_t value)   { Serial.print(value); }

void bench_print_hex(uint32_t value)
{
    Serial.print("0x");
    for (int shift = 28; shift >= 0; shift -= 4) Serial.print((value >> shift) & 0xFu, HEX);
}

void bench_line(void)
{
    Serial.println("------------------------------------------------------------");
}

void bench_print_row(const char *label, uint32_t mn, uint32_t mx)
{
    Serial.print("  ");
    Serial.print(label);
    for (int i = (int)strlen(label); i < 34; i++) Serial.print(' ');
    Serial.print("min ");
    Serial.print(mn);
    Serial.print("\tmax ");
    Serial.print(mx);
    Serial.println("\tcycles");
}

/* ------------------------------------------------------------------ lab.ino */
void bench_begin(const char *title)
{
    Serial.begin(115200);
    while (!Serial && millis() < 5000) { }        /* wait for the Serial Monitor */
    probe_init(PROBE_A, 9);
    probe_init(PROBE_B, 10);

    aec_overhead = 0u;
    uint32_t mn, mx;
    AEC_MEASURE(mn, mx, (void)0);                  /* an empty section: the cost of measuring */
    aec_overhead = mn;

    bench_line();
    Serial.println(title);
    Serial.println("Board XIAO SAMD21 | MCU SAMD21G18A | core Cortex-M0+ | 48 MHz");
    Serial.print("SysTick counts CPU cycles: ");
    Serial.println((AEC_SYST_CSR & (1u << 2)) ? "yes" : "NO (the numbers are not cycles)");
    Serial.print("Overhead subtracted from every result: ");
    Serial.print(aec_overhead);
    Serial.println(" cycles");
}

int bench_menu(const char *const titles[], int n)
{
    bench_line();
    for (int i = 0; i < n; i++) {
        Serial.print("  ");
        Serial.print(i + 1);
        Serial.print("  ");
        Serial.println(titles[i]);
    }
    Serial.print("Type a number and press Enter: ");
    for (;;) {
        while (Serial.available() == 0) { }
        int c = Serial.read();
        if (c >= '1' && c < '1' + n) {
            while (Serial.available() > 0) (void)Serial.read();    /* drop the Enter */
            Serial.println((char)c);
            return c - '0';
        }
    }
}
