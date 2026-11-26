/* P10.05 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static size_t ref(const char *const *c, size_t n, const char *in, char *out)
{
    size_t li = strlen(in); const char *m = NULL; size_t L = 0;
    for (size_t i = 0; i < n; i++) { if (strncmp(c[i], in, li) != 0) continue;
        if (!m) { m = c[i]; L = strlen(c[i]); } else { size_t j = 0; while (j < L && c[i][j] == m[j]) j++; L = j; } }
    if (!m) { out[0] = 0; return 0; }
    memcpy(out, m, L); out[L] = 0; return L;
}

int main(void)
{
    const char *c[8] = { "list", "log", "node", "save", "stat", "status", "time", "timers" }; char o[16];
    CHECK(complete(c, 8, "st", o) == 4 && strcmp(o, "stat") == 0); CHECK(complete(c, 8, "ti", o) == 4 && strcmp(o, "time") == 0);
    CHECK(complete(c, 8, "l", o) == 1 && strcmp(o, "l") == 0); CHECK(complete(c, 8, "sa", o) == 4 && strcmp(o, "save") == 0);
    CHECK(complete(c, 8, "x", o) == 0 && o[0] == 0); CHECK(complete(c, 8, "", o) == 0 || strcmp(o, "") == 0);
    CHECK(complete(c, 8, "timers", o) == 6); CHECK(complete(c, 8, "timersx", o) == 0);
    static char w[40][16]; const char *p[40]; uint32_t q = 5u; char r[16];
    for (int trial = 0; trial < 500; trial++) {
        size_t n = 1 + (size_t)trial % 40;
        for (size_t i = 0; i < n; i++) { bool dup; do { size_t L = 1 + (q = q * 1664525u + 1013904223u) % 6u;
            for (size_t j = 0; j < L; j++) { q = q * 1664525u + 1013904223u; w[i][j] = (char)('a' + (q >> 24) % 3u); } w[i][L] = 0;
            dup = false; for (size_t j = 0; j < i; j++) if (strcmp(w[i], w[j]) == 0) dup = true; } while (dup); p[i] = w[i]; }
        for (int rep = 0; rep < 10; rep++) { char in[4]; size_t L = (q = q * 1664525u + 1013904223u) % 4u;
            for (size_t j = 0; j < L; j++) { q = q * 1664525u + 1013904223u; in[j] = (char)('a' + (q >> 24) % 3u); } in[L] = 0;
            size_t want = ref(p, n, in, r); if (L == 0) continue;
            CHECK(complete(p, n, in, o) == want && strcmp(o, r) == 0); }
    }
    return check_report("P10.05");
}
