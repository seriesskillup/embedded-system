/* Lab 10.3 (§10.4) — a console with short forms.
 * The trie of the console's nine commands (Figure 10.4). First a fixed list of inputs, then your own: type a word
 * and press Enter (an empty line, or 30 s without a key, ends the lab). For each input: the command the trie
 * finds (or "unknown or ambiguous"), its character comparisons, and the cycles of the trie and of the strcmp
 * list (contrast.c, whole words only). Then your shortest form of each command.
 */
#include <AecBench.h>
#include "bst.h"
#include "contrast.h"
#include "your_turn.h"
#include "labs.h"

static const char *const cmds[9] = { "list", "log", "node", "remove", "save", "stat", "status", "time", "timers" };
static trie_t tr;

static void one(const char *w)
{
    uint32_t cmp = 0, lc = 0, mn, mx;
    uint8_t c = trie_lookup(&tr, w, true, &cmp);
    int l = cmd_lookup_linear(cmds, 9, w, &lc);
    bench_print("  "); bench_print(w); bench_print(" -> ");
    bench_print(c == NIL8 ? "unknown or ambiguous" : cmds[c]);
    bench_print("   trie compares "); bench_print_u32(cmp);
    bench_print(", strcmp list "); bench_print(l < 0 ? "no match" : "match"); bench_print(" after "); bench_print_u32(lc);
    bench_println(" compares");
    AEC_MEASURE(mn, mx, g_sink = trie_lookup(&tr, w, true, NULL));            bench_print_row("      trie_lookup               ", mn, mx);
    AEC_MEASURE(mn, mx, { uint32_t z = 0; g_sink = (uint32_t)cmd_lookup_linear(cmds, 9, w, &z); });
    bench_print_row("      strcmp list               ", mn, mx);
}

void lab_10_3(void)
{
    bench_println("Lab 10.3: a console with short forms");
    trie_init(&tr);
    for (uint8_t i = 0; i < 9u; i++) (void)trie_add(&tr, cmds[i], i);
    bench_print("  trie nodes: "); bench_print_u32(tr.used); bench_print(" ("); bench_print_u32(4u * tr.used); bench_println(" bytes)");
    static const char *const fixed[] = { "timers", "sa", "li", "r", "l", "st", "statu", "saxyz", "tiem" };
    for (int i = 0; i < 9; i++) one(fixed[i]);

    bench_println("Your words (Enter after each; an empty line ends):");
    for (;;) {
        char w[16]; size_t n = 0;
        for (;;) {
            int c = lab_read_byte(30000u);
            if (c < 0) { n = 0; break; }
            if (c == '\r' || c == '\n') { if (n == 0) continue; break; }
            if (n < sizeof w - 1u) w[n++] = (char)c;
        }
        if (n == 0) break;
        w[n] = '\0';
        one(w);
        if (w[0] == 'q' && w[1] == '\0') break;
    }

    bench_println("Your turn: the shortest form of each command (yours)");
    for (uint8_t i = 0; i < 9u; i++) {
        char f[16]; size_t k = yt_shortest_form(tr.n, cmds[i], f);
        bench_print("  "); bench_print(cmds[i]); bench_print(" -> ");
        bench_print(k ? f : "(none)");
        bench_println(k && trie_lookup(&tr, f, true, NULL) == i ? "   (the trie agrees)" : "   (the trie does NOT give this command)");
    }
}
