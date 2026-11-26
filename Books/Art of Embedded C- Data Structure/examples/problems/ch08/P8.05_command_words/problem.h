/* P8.05 — Service commands by hash (§8.3) */
#ifndef PROBLEM_H
#define PROBLEM_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CMD_SLOTS 32
void cmd_build(const char *const *words, int n);     /* n <= 16 */
int  cmd_find(const char *word);                     /* index in words[], or -1 */

#endif
