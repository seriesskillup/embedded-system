/* P13.04 — sample answer. Try the problem first! */
#include "../P13.04_sorted_words/problem.h"

#include <string.h>
static bool starts(const char *w, const char *s) { while (*s && *w == *s) { w++; s++; } return *s == '\0'; }

int find_word(const char *const *words, int n, const char *s)
{
    int lo = 0, hi = n;                                           /* the lower bound: the first word >= s */
    while (lo < hi) { int mid = lo + (hi - lo) / 2; if (strcmp(words[mid], s) < 0) lo = mid + 1; else hi = mid; }
    if (lo == n || !starts(words[lo], s)) return -1;              /* no word begins with s */
    if (strcmp(words[lo], s) == 0) return lo;                     /* a whole word wins */
    if (lo + 1 < n && starts(words[lo + 1], s)) return -2;        /* sorted: the others would follow at once */
    return lo;
}
