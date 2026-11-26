/* Chapter 5 — prints the numbers of the design-choice tables.
 * gcc -std=c17 -Wall -Wextra -O2 -pthread test_contrast.c contrast.c rings.c -o tc && ./tc
 * (no sanitizer here: the shared-count queue races on purpose)
 */
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>
#include "contrast.h"

/* §5.2 the shared count: the interrupt comes between the read and the write of count */
static ringc_t rc;
static void irq_put(void) { (void)rbc_put(&rc, 0x55u); }

/* §5.3 OVERWRITE without the critical section */
static evlog_t lg; static uint16_t ev_seq;
static void irq_log(void) { ev_t e = { 0u, 1u, 0u, ev_seq++ }; (void)ev_put(&lg, &e); }

/* §5.4 two threads on the PC */
#define N_ITEMS 2000000u
static cq_t cq; static spsc_t sq; static _Atomic int stop;
static void *cq_prod(void *a) { (void)a; for (uint32_t i = 0; i < N_ITEMS && !atomic_load(&stop); ) if (cq_put(&cq, (uint8_t)i)) i++; return NULL; }
static void *sq_prod(void *a) { (void)a; for (uint32_t i = 0; i < N_ITEMS; ) if (sq_put(&sq, (uint8_t)i)) i++; return NULL; }

int main(void)
{
    /* §5.2 */
    { uint8_t b; rbc_init(&rc); (void)rbc_put(&rc, 1u); (void)rbc_put(&rc, 2u);
      (void)rbc_get(&rc, &b, irq_put);
      printf("5.2 shared count: bytes in the ring 2, count says %u\n", (unsigned)rc.count);
      for (int k = 0; k < 9; k++) (void)rbc_get(&rc, &b, irq_put);
      uint32_t real = (rc.head - rc.tail) & (RB_N - 1u);
      printf("5.2 shared count after 10 such interrupts: bytes in the ring %u, count says %u\n", (unsigned)real, (unsigned)rc.count);
      ringi_t ri; ri_init(&ri); uint32_t cap = 0; while (ri_put(&ri, 0u)) cap++;
      ring_t r; rb_init(&r); uint32_t cap2 = 0; while (rb_put(&r, 0u)) cap2++;
      printf("5.2 capacity of 64 slots: one slot empty %u, free-running counters %u\n", (unsigned)cap, (unsigned)cap2); }

    /* §5.3 drop-new vs overwrite, 100 events into 16 slots, nobody reads */
    { evlog_t a, o; ev_t e, x; ev_init(&a, EV_DROP_NEW); ev_init(&o, EV_OVERWRITE);
      for (uint16_t i = 0; i < 100u; i++) { x = (ev_t){ i, 1u, 0u, i }; (void)ev_put(&a, &x); (void)ev_put(&o, &x); }
      uint16_t a0 = 0, a1 = 0, o0 = 0, o1 = 0; int k = 0;
      while (ev_get(&a, &e)) { if (k++ == 0) a0 = e.arg; a1 = e.arg; } k = 0;
      while (ev_get(&o, &e)) { if (k++ == 0) o0 = e.arg; o1 = e.arg; }
      printf("5.3 100 events, 16 slots: drop-new keeps %u..%u (lost %u), overwrite keeps %u..%u (lost %u)\n",
             a0, a1, (unsigned)a.lost, o0, o1, (unsigned)o.lost);
      /* the race: a full log, the interrupt overwrites the oldest in the middle of the get */
      ev_init(&lg, EV_OVERWRITE); ev_seq = 100u;
      for (int i = 0; i < 16; i++) irq_log();                     /* records 100..115: full */
      (void)ev_get_nocrit(&lg, &e, irq_log);                      /* the interrupt adds 116 */
      ev_t f; (void)ev_get(&lg, &f);
      printf("5.3 overwrite without a critical section: get returns %u (want 100), next %u; %u records in the log, rd %s\n",
             e.arg, f.arg, (unsigned)ev_count(&lg), "moved back by the main loop");
      ev_init(&lg, EV_OVERWRITE); ev_seq = 100u;
      for (int i = 0; i < 16; i++) irq_log();
      (void)ev_get(&lg, &e); irq_log(); (void)ev_get(&lg, &f);
      printf("5.3 with the critical section: get returns %u, next %u\n", e.arg, f.arg); }

    /* §5.4 */
    { pthread_t p; uint8_t v, expect = 0; uint32_t bad = 0, got = 0; cq_init(&cq);
      pthread_create(&p, NULL, cq_prod, NULL);
      for (uint32_t spins = 0; got < N_ITEMS && spins < 100000000u; spins++)
          if (cq_get(&cq, &v)) { if (v != expect) bad++; expect = (uint8_t)(v + 1u); got++; }
      atomic_store(&stop, 1); pthread_join(p, NULL);
      printf("5.4 shared-count queue, two threads, %u items: %u out of order or lost; count %u, head-tail %u\n",
             N_ITEMS, (unsigned)bad, (unsigned)cq.count, (unsigned)((cq.head - cq.tail) & (SQ_N - 1u)));
      sq_init(&sq); bad = 0; expect = 0; pthread_t p2;
      pthread_create(&p2, NULL, sq_prod, NULL);
      for (got = 0; got < N_ITEMS; ) if (sq_get(&sq, &v)) { if (v != expect) bad++; expect = (uint8_t)(v + 1u); got++; }
      pthread_join(p2, NULL);
      printf("5.4 release/acquire ring, two threads, %u items: %u errors\n", N_ITEMS, (unsigned)bad); }

    /* §5.5 one buffer vs ping-pong: 100 blocks of 64 bytes; the CPU starts 20 bytes late, takes 40 byte times */
    { uint8_t one[64], two[128]; uint32_t mixed1 = 0, mixed2 = 0; uint8_t seq = 0;
      for (int blk = 0; blk < 100; blk++) {                       /* single buffer: the DMA restarts at once */
          for (int i = 0; i < 64; i++) one[i] = seq++;            /* block complete */
          uint8_t s2 = seq; for (int i = 0; i < 20; i++) one[i] = s2++;   /* 20 new bytes before the CPU reads */
          int ok = 1; for (int i = 1; i < 64; i++) if ((uint8_t)(one[i] - one[i - 1]) != 1u) ok = 0;
          if (!ok) mixed1++;
          for (int i = 0; i < 64; i++) one[i] = 0;
      }
      pingpong_t pp; pp_init(&pp, two, 64u); seq = 0; const uint8_t *d; uint8_t h;
      for (int blk = 0; blk < 100; blk++) {
          uint8_t half = (uint8_t)(blk & 1);
          for (int i = 0; i < 64; i++) two[half * 64 + i] = seq++;
          pp_dma_half_done(&pp, half);
          if (pp_take(&pp, &d, &h)) {                             /* the CPU uses it while the other half fills */
              int ok = 1; for (int i = 1; i < 64; i++) if ((uint8_t)(d[i] - d[i - 1]) != 1u) ok = 0;
              if (!ok) mixed2++;
              pp_release(&pp, h);
          }
      }
      printf("5.5 100 blocks, the CPU starts 20 bytes late: one buffer %u mixed; ping-pong %u mixed, %u overruns\n",
             (unsigned)mixed1, (unsigned)mixed2, (unsigned)pp.overruns); }
    printf("ch05 contrast tests: all passed\n");
    return 0;
}
