/* Chapter 2 — Bit Sets. Portable C17, no heap.
 * §2.1.3 bit operations: the lowest 1 bit, popcount (Kernighan, SWAR), the position of one bit (no CLZ on the M0+);
 * §2.2 a set of up to 32 items in one word: which nodes were heard; visit the 1 bits, lowest first;
 * §2.3 more than 32 items: an array of words, ranges across words, and the duplicate window of a node;
 * §2.4 event flags shared with interrupts: post, take all at once, handle the lowest first;
 * §2.5 every subset: counting in binary (the power budget). */
#ifndef BITS_H
#define BITS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#if defined(__has_include)
#if __has_include("bits_cfg.h")
#include "bits_cfg.h"                       /* the critical section on the target (lab, project) */
#endif
#endif
#ifndef CRIT_ENTER
#define CRIT_ENTER() do { } while (0)
#define CRIT_EXIT()  do { } while (0)
#endif
#ifdef __cplusplus
extern "C" {
#endif

/* §2.1.3 */
static inline uint32_t lowest_set(uint32_t x)   { return x & (0u - x); }   /* keep only the lowest 1 */
static inline uint32_t clear_lowest(uint32_t x) { return x & (x - 1u); }   /* remove the lowest 1 */
static inline bool     is_pow2(uint32_t x)      { return x != 0u && (x & (x - 1u)) == 0u; }
int      popcount_kern(uint32_t x);             /* one pass per 1 bit */
int      popcount_swar(uint32_t x);             /* fixed: about 12 operations, no loop, no table */
unsigned bit_index(uint32_t one_bit);           /* the position of a single 1 bit, 0..31 (de Bruijn) */

/* §2.2 a set of up to 32 items: item k is bit k */
typedef uint32_t set32;
static inline set32 set_add(set32 s, unsigned k) { return s | (1u << k); }
static inline set32 set_del(set32 s, unsigned k) { return s & ~(1u << k); }
static inline bool  set_has(set32 s, unsigned k) { return (s >> k) & 1u; }
size_t set_to_list(set32 s, uint8_t *out);      /* the 1 bits (the numbers), lowest first; returns how many */

/* §2.3 an array of words: item k is bit k & 31 of word k >> 5 */
static inline void bs_set(uint32_t *w, unsigned k)         { w[k >> 5] |= 1u << (k & 31u); }
static inline void bs_clear(uint32_t *w, unsigned k)       { w[k >> 5] &= ~(1u << (k & 31u)); }
static inline bool bs_test(const uint32_t *w, unsigned k)  { return (w[k >> 5] >> (k & 31u)) & 1u; }
void     bs_set_range(uint32_t *w, unsigned first, unsigned n);          /* bits first .. first+n-1 */
void     bs_clear_range(uint32_t *w, unsigned first, unsigned n);
unsigned bs_count_range(const uint32_t *w, unsigned first, unsigned n);

/* §2.3 the duplicate window of one node: the last 64 sequence numbers (16-bit, they wrap), in 2 words */
#define WIN_BITS   64u                          /* a power of 2, less than half of 65 536 */
#define WIN_RESYNC 16u                          /* this many rejects in a row: the node restarted */
typedef enum { SEQ_NEW, SEQ_LATE, SEQ_DUP, SEQ_OLD } seq_result_t;
typedef struct {
    uint32_t seen[WIN_BITS / 32u];              /* bit (seq & 63): received; every bit outside the window is 0 */
    uint16_t head;                              /* the newest sequence number received */
    uint8_t  started, reject_run;
} seqwin_t;                                     /* 12 bytes */
void         seqwin_init(seqwin_t *w);
seq_result_t seqwin_check(seqwin_t *w, uint16_t seq, uint32_t *lost, bool *resync);
unsigned     seqwin_holes(const seqwin_t *w);   /* numbers in the window not received (yet) */

/* §2.4 event flags: interrupts post, the main loop takes them all at once */
static inline void ev_post_isr(volatile uint32_t *f, uint32_t bits) { *f |= bits; }   /* one interrupt priority only */
void     ev_post(volatile uint32_t *f, uint32_t bits);   /* from the main loop: a critical section */
uint32_t ev_take_all(volatile uint32_t *f);              /* copy and clear, with interrupts off for both */
int      ev_next(uint32_t *pending);                     /* the lowest event of a local copy, cleared; -1 if none */

/* §2.5 every subset of n loads (n <= 16): the most valuable set within a power limit */
uint32_t best_loads(const uint8_t *watt, const uint8_t *value, unsigned n, uint32_t limit_w);
#ifdef __cplusplus
}
#endif
#endif
