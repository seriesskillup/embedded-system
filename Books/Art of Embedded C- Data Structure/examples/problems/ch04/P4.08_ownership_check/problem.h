/* P4.08 — Check the ownership table (§4.5) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum { CX_MAIN = 0, CX_ISR = 1 } cx_t;
typedef enum { A_READ, A_WRITE, A_RMW } akind_t;
typedef struct { uint8_t var; cx_t ctx; akind_t kind; uint8_t size; bool protected_; } access_t;
enum { R1 = 1, R2 = 2, R3 = 4 };
int check_owners(const access_t *acc, int n, uint8_t *flags, int nvars);

#endif
