/* Chapter 3 labs — the "Your turn" functions (src/your_turn.c). */
#ifndef YOUR_TURN_H
#define YOUR_TURN_H
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

size_t   drop_repeats_mine(int16_t *a, size_t n);                        /* Lab 3.1 */
void     prefix16_build_mine(const uint16_t *x, size_t n, uint16_t *pre); /* Lab 3.2 */
uint16_t range16_avg_mine(const uint16_t *pre, size_t l, size_t r);      /* Lab 3.2 */
int16_t  ntc_mine(uint16_t v);                                        /* the Lab Manual */

#ifdef __cplusplus
}
#endif
#endif
