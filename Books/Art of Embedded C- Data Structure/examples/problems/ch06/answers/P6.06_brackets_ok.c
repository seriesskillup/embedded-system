/* P6.06 — sample answer. Try the problem first! */
#include "../P6.06_brackets_ok/problem.h"

int brackets_ok(const char *line)
{
    char st[16];                                  /* the closing brackets we expect */
    unsigned top = 0;
    for (const char *p = line; *p != '\0'; p++) {
        char ch = *p;
        char want = (ch == '(') ? ')' : (ch == '[') ? ']' : (ch == '{') ? '}' : 0;
        if (want != 0) {
            if (top == sizeof st) return -1;      /* deeper than 16 */
            st[top++] = want;
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (top == 0u || st[--top] != ch) return 0;
        }
    }
    return top == 0u;
}
