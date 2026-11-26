/* P10.05 — sample answer. Try the problem first! */
#include "../P10.05_complete_command/problem.h"

#include <string.h>

typedef struct { char c; uint8_t child, sib, end; } tn_t;    /* a trie node; end = 1: a command ends here */

size_t complete(const char *const *cmds, size_t n, const char *in, char *out)
{
    tn_t t[256]; uint8_t used = 1; t[0] = (tn_t){ 0, 0xFF, 0xFF, 0 };
    for (size_t i = 0; i < n; i++) {                          /* build the trie (§10.4) */
        uint8_t node = 0;
        for (const char *s = cmds[i]; *s; s++) {
            uint8_t *link = &t[node].child;
            while (*link != 0xFF && t[*link].c != *s) link = &t[*link].sib;
            if (*link == 0xFF) { t[used] = (tn_t){ *s, 0xFF, 0xFF, 0 }; *link = used++; }
            node = *link;
        }
        t[node].end = 1;
    }
    uint8_t node = 0; size_t k = 0;
    for (const char *s = in; *s; s++) {                       /* follow the input */
        uint8_t c = t[node].child;
        while (c != 0xFF && t[c].c != *s) c = t[c].sib;
        if (c == 0xFF) { out[0] = '\0'; return 0; }           /* no command begins with in */
        out[k++] = *s; node = c;
    }
    while (!t[node].end && t[node].child != 0xFF && t[t[node].child].sib == 0xFF) {   /* one way on: take it */
        node = t[node].child; out[k++] = t[node].c;
    }
    out[k] = '\0';
    return k;
}
