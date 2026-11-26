/* P10.06 — sample answer. Try the problem first! */
#include "../P10.06_commands_with_prefix/problem.h"

#define TN 1024u                                         /* 64 words of at most 15 letters fit */
#define NIL 0xFFFFu
static char     tc[TN];                                   /* the letter of each trie node */
static uint16_t child[TN], sib[TN];                       /* first child, next sibling: siblings in letter order */
static int16_t  word[TN];                                 /* the index of the word that ends here, or -1 */

size_t with_prefix(const char *const *cmds, size_t n, const char *prefix, const char **out, size_t cap)
{
    uint16_t used = 1; child[0] = sib[0] = NIL; word[0] = -1;
    for (size_t i = 0; i < n; i++) {                       /* build the trie, children kept in letter order */
        uint16_t node = 0;
        for (const char *s = cmds[i]; *s; s++) {
            uint16_t *link = &child[node];
            while (*link != NIL && tc[*link] < *s) link = &sib[*link];
            if (*link == NIL || tc[*link] != *s) {         /* insert the new child at its place */
                tc[used] = *s; child[used] = NIL; word[used] = -1; sib[used] = *link; *link = used++;
            }
            node = *link;
        }
        word[node] = (int16_t)i;
    }
    uint16_t node = 0;
    for (const char *s = prefix; *s; s++) {                /* follow the prefix */
        uint16_t c = child[node];
        while (c != NIL && tc[c] != *s) c = sib[c];
        if (c == NIL) return 0;
        node = c;
    }
    uint16_t stack[TN]; size_t top = 0, k = 0;             /* depth first below that node, smallest letter first */
    stack[top++] = node;
    while (top > 0) {
        uint16_t x = stack[--top];
        if (word[x] >= 0) { if (k < cap) out[k] = cmds[word[x]]; k++; }   /* a word before its longer words */
        uint16_t kids[26]; size_t nk = 0;
        for (uint16_t c = child[x]; c != NIL; c = sib[c]) kids[nk++] = c;
        while (nk > 0) stack[top++] = kids[--nk];         /* pushed in reverse: the smallest letter is on top */
    }
    return k;
}
