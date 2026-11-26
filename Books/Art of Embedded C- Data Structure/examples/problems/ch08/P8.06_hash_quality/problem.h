/* P8.06 — Test a hash on your IDs (§8.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
static inline uint32_t hash_mix32(uint32_t key, unsigned bits)     /* §8.3, 1 <= bits <= 31 */
{
    key ^= key >> 16;  key *= 0x7feb352du;
    key ^= key >> 15;  key *= 0x846ca68bu;
    key ^= key >> 16;
    return key >> (32u - bits);
}
void hash_quality(const uint32_t *ids, size_t n, unsigned bits, uint32_t *used, uint32_t *max_load);   /* bits <= 10 */

#endif
