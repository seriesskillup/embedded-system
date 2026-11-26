/* P13.02 — sample answer. Try the problem first! */
#include "../P13.02_ring_margin/problem.h"

uint32_t longest_pass_us(uint32_t ring_n, uint32_t byte_us, uint32_t isr_us)
{
    uint64_t window = (uint64_t)ring_n * byte_us;                 /* the time to fill the empty ring */
    uint64_t stolen = (uint64_t)ring_n * isr_us;                  /* what the interrupts take from it */
    return window > stolen ? (uint32_t)(window - stolen) : 0u;
}

bool fits(const uint32_t *parts_us, size_t n, uint32_t ring_n, uint32_t byte_us, uint32_t isr_us)
{
    uint64_t sum = 0;                                             /* 64 bits: many large parts cannot wrap */
    for (size_t i = 0; i < n; i++) sum += parts_us[i];
    return sum <= longest_pass_us(ring_n, byte_us, isr_us);
}
