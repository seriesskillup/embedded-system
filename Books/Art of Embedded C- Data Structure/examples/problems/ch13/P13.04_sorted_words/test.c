/* P13.04 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

static uint32_t rs = 7u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
#include <string.h>
static const char *const W[17] = { "heard", "hold", "list", "log", "mesh", "node", "remove", "save", "set", "show",
                                   "spell", "stat", "status", "temp", "time", "timers", "undo" };
static int ref(const char *const *w, int n, const char *s)       /* the slow, obvious model */
{
    size_t l = strlen(s); int hit = -1, k = 0;
    for (int i = 0; i < n; i++) if (strcmp(w[i], s) == 0) return i;
    for (int i = 0; i < n; i++) if (strncmp(w[i], s, l) == 0) { hit = i; k++; }
    return k == 0 ? -1 : k == 1 ? hit : -2;
}
int main(void)
{
    CHECK(find_word(W, 17, "stat") == 11); CHECK(find_word(W, 17, "sh") == 9); CHECK(find_word(W, 17, "st") == -2);
    CHECK(find_word(W, 17, "ti") == -2); CHECK(find_word(W, 17, "timer") == 15); CHECK(find_word(W, 17, "x") == -1);
    CHECK(find_word(W, 17, "u") == 16); CHECK(find_word(W, 17, "a") == -1); CHECK(find_word(W, 17, "") == -2);
    CHECK(find_word(W, 1, "") == 0); CHECK(find_word(W, 17, "timers") == 15); CHECK(find_word(W, 17, "timersx") == -1);
    char s[8];
    for (int t = 0; t < 20000; t++) {
        size_t l = rnd() % 5u;
        for (size_t i = 0; i < l; i++) s[i] = "aehilmnorstuv"[rnd() % 13u];
        s[l] = '\0';
        if (rnd() % 2u) { const char *w = W[rnd() % 17u]; size_t m = 1 + rnd() % strlen(w); memcpy(s, w, m); s[m] = '\0'; }
        int n = 1 + (int)(rnd() % 17u);
        CHECK(find_word(W, n, s) == ref(W, n, s));
    }
    return check_report("P13.04");
}
