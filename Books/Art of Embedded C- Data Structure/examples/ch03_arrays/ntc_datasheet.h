/* Chapter 3 — the NTC data sheet in C, for the host tests only (generated: ntc_datasheet.c). */
#ifndef NTC_DATASHEET_H
#define NTC_DATASHEET_H
double ds_temp_of_ohm(double r);   /* NTC resistance (ohm) -> degC, from the R-T table */
double ds_dC_of_adc(double v);     /* ADC value -> 0.1 degC (divider 3.3 V - NTC - A0 - 10 kOhm - GND) */
double ds_adc_of_temp(double t);   /* degC -> ADC value, not rounded */
#endif
