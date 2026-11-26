/* P10.06 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static int cmps(const void *a, const void *b) { return strcmp(*(const char *const *)a, *(const char *const *)b); }

int main(void)
{
    const char *c[8] = { "timers", "log", "save", "status", "list", "time", "stat", "node" }; const char *o[64];
    for (size_t i = 0; i < 64; i++) o[i] = "";
    CHECK(with_prefix(c, 8, "s", o, 64) == 3 && strcmp(o[0], "save") == 0 && strcmp(o[1], "stat") == 0 && strcmp(o[2], "status") == 0);
    CHECK(with_prefix(c, 8, "t", o, 64) == 2 && strcmp(o[0], "time") == 0 && strcmp(o[1], "timers") == 0);
    CHECK(with_prefix(c, 8, "x", o, 64) == 0); CHECK(with_prefix(c, 8, "", o, 64) == 8 && strcmp(o[0], "list") == 0);
    CHECK(with_prefix(c, 8, "s", o, 1) == 3 && strcmp(o[0], "save") == 0);
    static char w[64][16]; const char *p[64], *r[64]; uint32_t q = 9u;
    for (int trial = 0; trial < 500; trial++) {
        size_t n = 1 + (size_t)trial % 64;
        for (size_t i = 0; i < n; i++) { bool dup; do { size_t L = 1 + (q = q * 1664525u + 1013904223u) % 6u;
            for (size_t j = 0; j < L; j++) { q = q * 1664525u + 1013904223u; w[i][j] = (char)('a' + (q >> 24) % 4u); } w[i][L] = 0;
            dup = false; for (size_t j = 0; j < i; j++) if (strcmp(w[i], w[j]) == 0) dup = true; } while (dup); p[i] = w[i]; }
        for (int rep = 0; rep < 5; rep++) { char in[4]; size_t L = (q = q * 1664525u + 1013904223u) % 3u;
            for (size_t j = 0; j < L; j++) { q = q * 1664525u + 1013904223u; in[j] = (char)('a' + (q >> 24) % 4u); } in[L] = 0;
            size_t m = 0; for (size_t i = 0; i < n; i++) if (strncmp(p[i], in, L) == 0) r[m++] = p[i];
            qsort(r, m, sizeof r[0], cmps);
            size_t cap = (rep == 4) ? 2 : 64;
            for (size_t i = 0; i < 64; i++) o[i] = "";
            CHECK(with_prefix(p, n, in, o, cap) == m);
            for (size_t i = 0; i < m && i < cap; i++) CHECK(strcmp(o[i], r[i]) == 0); }
    }
    return check_report("P10.06");
}
