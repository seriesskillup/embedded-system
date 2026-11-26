/* P6.01 — sample answer. Try the problem first! */
#include "../P6.01_keypad_clean/problem.h"

size_t keypad_clean(const char *keys, char *out, size_t cap)
{
    size_t top = 0, over = 0;               /* out[0..top) is the stack */
    for (; *keys != '\0'; keys++) {
        if (*keys == '*') {                 /* pop: the digit that was typed last */
            if (over > 0u) over--;          /* it was one that did not fit */
            else if (top > 0u) top--;
        } else if (top < cap) {
            out[top++] = *keys;             /* push */
        } else {
            over++;                         /* no room: count it, so that a later '*' deletes it */
        }
    }
    out[top] = '\0';
    return top;
}
