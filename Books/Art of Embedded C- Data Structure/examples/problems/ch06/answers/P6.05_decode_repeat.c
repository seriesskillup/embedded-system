/* P6.05 — sample answer. Try the problem first! */
#include "../P6.05_decode_repeat/problem.h"

int32_t decode_repeat(const char *cmd, char *out, size_t cap)
{
    struct { size_t start; uint32_t k; } st[DECODE_DEPTH];
    size_t top = 0, len = 0;
    uint32_t k = 0;
    for (const char *p = cmd; *p != '\0'; p++) {
        char ch = *p;
        if (ch >= '0' && ch <= '9') {
            k = k * 10u + (uint32_t)(ch - '0');
            if (k > 99u) return -1;
        } else if (ch == '[') {
            if (top == DECODE_DEPTH) return -1;   /* deeper than the stack */
            st[top].start = len; st[top].k = (k == 0u) ? 1u : k; top++;
            k = 0;
        } else if (ch == ']') {
            if (top == 0u) return -1;             /* no matching '[' */
            top--;
            size_t part = len - st[top].start;
            if (part * (st[top].k - 1u) > cap - len) return -1;   /* does not fit */
            for (uint32_t r = 1u; r < st[top].k; r++) {
                for (size_t i = 0; i < part; i++) out[len + i] = out[st[top].start + i];
                len += part;
            }
        } else {
            if (len == cap) return -1;
            out[len++] = ch;
        }
    }
    if (top != 0u) return -1;                     /* a '[' was not closed */
    out[len] = '\0';
    return (int32_t)len;
}
