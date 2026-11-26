/* P8.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(crc32((const uint8_t *)"123456789", 9) == 0xCBF43926u);
    CHECK(crc32((const uint8_t *)"", 0) == 0u);
    CHECK(crc32((const uint8_t *)"a", 1) == 0xE8B7BE43u);
    CHECK(crc32((const uint8_t *)"The quick brown fox jumps over the lazy dog", 43) == 0x414FA339u);
    uint8_t big[1000]; for (int i = 0; i < 1000; i++) big[i] = (uint8_t)(i * 7);
    uint32_t c = crc32(big, 1000);
    for (int b = 0; b < 8000; b += 37) { big[b / 8] ^= (uint8_t)(1u << (b % 8)); CHECK(crc32(big, 1000) != c); big[b / 8] ^= (uint8_t)(1u << (b % 8)); }
    return check_report("P8.01");
}
