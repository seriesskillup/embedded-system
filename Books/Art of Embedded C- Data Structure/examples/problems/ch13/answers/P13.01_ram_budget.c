/* P13.01 — sample answer. Try the problem first! */
#include "../P13.01_ram_budget/problem.h"

int32_t budget(const part_t *parts, size_t n, uint32_t ram, uint32_t reserve_pct, size_t *worst)
{
    uint32_t sum = 0; size_t w = 0;
    for (size_t i = 0; i < n; i++) {
        sum += parts[i].bytes;
        if (parts[i].bytes > parts[w].bytes) w = i;           /* strictly larger: the lowest index on a tie */
    }
    *worst = w;
    uint32_t reserve = (ram * reserve_pct + 99u) / 100u;      /* rounded up: the reserve is never too small */
    return (int32_t)ram - (int32_t)sum - (int32_t)reserve;
}
