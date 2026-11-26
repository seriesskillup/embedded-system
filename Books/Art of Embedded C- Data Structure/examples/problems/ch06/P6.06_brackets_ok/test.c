/* P6.06 — tests. Build and run:
 *   gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
 */
#include <stdint.h>
#include <string.h>
#include "problem.h"
#include "../../common/check.h"

int main(void)
{
    CHECK(brackets_ok("set{led[0](on)}") == 1);
    CHECK(brackets_ok("a(b]c") == 0);
    CHECK(brackets_ok("((") == 0);
    CHECK(brackets_ok(")(") == 0);
    CHECK(brackets_ok("") == 1 && brackets_ok("no brackets") == 1);
    char s[80];
    memset(s, '(', 16); memset(s + 16, ')', 16); s[32] = '\0'; CHECK(brackets_ok(s) == 1);
    memset(s, '(', 17); memset(s + 17, ')', 17); s[34] = '\0'; CHECK(brackets_ok(s) == -1);
    uint32_t r = 5u;
    const char *br = "()[]{}x";
    for (int t = 0; t < 20000; t++) {
        size_t n = (size_t)(t % 30);
        for (size_t i = 0; i < n; i++) { r = r * 1664525u + 1013904223u; s[i] = br[(r >> 24) % 7u]; }
        s[n] = '\0';
        char st[64]; int top = 0, want = 1, deep = 0;
        for (size_t i = 0; i < n && want == 1; i++) {
            char ch = s[i];
            if (ch == '(' || ch == '[' || ch == '{') { if (top == 16) deep = 1; st[top++] = ch == '(' ? ')' : ch == '[' ? ']' : '}'; }
            else if (ch == ')' || ch == ']' || ch == '}') { if (top == 0 || st[--top] != ch) want = 0; }
        }
        if (want == 1 && top != 0) want = 0;
        int got = brackets_ok(s);
        if (deep) CHECK(got == -1 || got == 0); else CHECK(got == want);
    }
    return check_report("P6.06");
}
