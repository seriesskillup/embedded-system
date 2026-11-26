/* P6.05 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    char out[257];                            /* cap + 1 */
    CHECK(decode_repeat("3[ab]2[c]", out, 255) == 8 && strcmp(out, "abababcc") == 0);
    CHECK(decode_repeat("2[r3[g]]", out, 255) == 8 && strcmp(out, "rgggrggg") == 0);
    CHECK(decode_repeat("xyz", out, 255) == 3 && strcmp(out, "xyz") == 0);
    CHECK(decode_repeat("", out, 255) == 0 && out[0] == '\0');
    CHECK(decode_repeat("10[a]", out, 255) == 10);
    CHECK(decode_repeat("2[b", out, 255) == -1);
    CHECK(decode_repeat("b]", out, 255) == -1);
    CHECK(decode_repeat("99[ab]", out, 255) == 198);
    CHECK(decode_repeat("99[ab]", out, 197) == -1);
    CHECK(decode_repeat("2[2[2[2[2[2[2[2[a]]]]]]]]", out, 255) == -1);   /* 8 levels: 256 letters do not fit in 255 */
    CHECK(decode_repeat("2[2[2[2[2[2[2[2[a]]]]]]]]", out, 256) == 256);
    CHECK(decode_repeat("1[1[1[1[1[1[1[1[1[a]]]]]]]]]", out, 255) == -1);    /* 9 levels */
    CHECK(decode_repeat("1[1[1[1[1[1[1[1[a]]]]]]]]b", out, 255) == 2 && strcmp(out, "ab") == 0);
    return check_report("P6.05");
}
