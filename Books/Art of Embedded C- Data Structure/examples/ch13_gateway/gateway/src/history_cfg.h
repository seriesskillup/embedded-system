/* Chapter 13 — the box temperature in the whole gateway: one sample per minute for an hour, not one per second.
 * 60 samples and 61 totals: 366 bytes instead of Chapter 3's 21.6 KB, which alone would not fit beside the rest. */
#define HIST_N 60u
