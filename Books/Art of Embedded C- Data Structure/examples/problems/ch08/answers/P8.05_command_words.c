/* P8.05 — sample answer. Try the problem first! */
#include "../P8.05_command_words/problem.h"

#include <string.h>

static uint32_t fnv(const char *s) { uint32_t h = 2166136261u; while (*s) { h ^= (uint8_t)*s++; h *= 16777619u; } return h; }
static uint32_t mix5(uint32_t k) { k ^= k >> 16; k *= 0x7feb352du; k ^= k >> 15; k *= 0x846ca68bu; k ^= k >> 16; return k >> 27; }

static const char *const *g_words;
static int8_t slot[CMD_SLOTS];                       /* index into g_words, or -1 */

void cmd_build(const char *const *words, int n)
{
    g_words = words;
    for (int i = 0; i < CMD_SLOTS; i++) slot[i] = -1;
    for (int i = 0; i < n; i++) {
        uint32_t s = mix5(fnv(words[i]));
        while (slot[s] >= 0) s = (s + 1u) & (CMD_SLOTS - 1u);   /* n <= 16: a free slot always exists */
        slot[s] = (int8_t)i;
    }
}

int cmd_find(const char *word)
{
    uint32_t s = mix5(fnv(word));
    for (int p = 0; p < CMD_SLOTS && slot[s] >= 0; p++, s = (s + 1u) & (CMD_SLOTS - 1u))
        if (strcmp(g_words[slot[s]], word) == 0) return slot[s];   /* the same hash is not the same word */
    return -1;
}
