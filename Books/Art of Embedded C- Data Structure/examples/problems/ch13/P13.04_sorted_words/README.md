# P13.04 (M) — The console without a trie: a sorted array of words

Chapter 13, §13.2. Level: **Medium**.

**The situation.** The gateway's console has 17 words, in alphabetical order, and accepts a unique prefix. Chapter 10 used a trie of 60 nodes (240 bytes); a sorted array of the words and a binary search may do the same with less flash. A word that is a whole word wins (`stat`); a prefix of exactly one word gives that word (`sh` → `show`); a prefix of several, or of a word that is also a prefix of a longer one, is ambiguous, as in Chapter 10.

**Your task.** Complete `find_word(words, n, s)`: `words` is sorted; return the index of the word `s`, or of the only word that begins with `s`, or −1 (no word) or −2 (ambiguous). An empty `s` is ambiguous when `n > 1`.

**Example.** With the 17 words: `stat` → 11, `sh` → 9 (`show`), `st` → −2, `ti` → −2, `timer` → 15, `x` → −1.

**Hint.** the lower bound of `s` (Chapter 3, §3.1.2) is the first word ≥ `s`; if it starts with `s`, check the next word: does it start with `s` too? (§13.2).

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t -lm && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P13.04_sorted_words.c`. Try the problem first.
