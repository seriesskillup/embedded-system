/* P6.01 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static size_t ref(const char *k, char *o, size_t cap)
{
    size_t n = 0, over = 0;              /* over: digits that did not fit and are still counted */
    for (; *k; k++) {
        if (*k == '*') { if (over) over--; else if (n) n--; }
        else if (n < cap) o[n++] = *k; else over++;
    }
    o[n] = '\0';
    return n;
}

int main(void)
{
    char out[40], want[40];
    CHECK(keypad_clean("12*34**5", out, 16) == 2u && strcmp(out, "15") == 0);
    CHECK(keypad_clean("**7", out, 16) == 1u && strcmp(out, "7") == 0);
    CHECK(keypad_clean("1*", out, 16) == 0u && strcmp(out, "") == 0);
    CHECK(keypad_clean("", out, 16) == 0u && strcmp(out, "") == 0);
    uint32_t r = 9u; char in[64];
    for (int t = 0; t < 20000; t++) {
        size_t n = (size_t)(t % 40);
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; in[i] = ((r >> 24) % 3u == 0u) ? '*' : (char)('0' + (r >> 20) % 10u); }
        in[n] = '\0';
        size_t cap = 30u;
        size_t w = ref(in, want, cap), g = keypad_clean(in, out, cap);
        CHECK(g == w && strcmp(out, want) == 0);
    }
    return check_report("P6.01");
}
