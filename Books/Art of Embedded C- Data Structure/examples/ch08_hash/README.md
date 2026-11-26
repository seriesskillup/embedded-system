# Chapter 8 — Direct Tables and Hash Tables

One system runs through the book: the radio gateway, here receiving binary packets
from up to 16 nodes (type, 32-bit node ID, sequence number, payload, CRC-16).

| File | Context | What it shows |
|---|---|---|
| `hashcrc.h`, `hashcrc.c` | host-run, target | the packet fields; dispatch by the type byte (§8.2); `hash_mul32`, `hash_mix32`, FNV-1a (§8.3); the node table: 32 slots, a probe bound of 8, tombstones, `seq_is_new` (§8.4); parity, 8-bit sum, Fletcher-16, CRC-16/CCITT bitwise and with a table, `pkt_put_crc` / `pkt_crc_ok` (the CRC primer, §8.1.3) |
| `crc16_table.c` | host-run, target | the 256-entry CRC table, made on the PC, `const` (512 bytes of flash) |
| `test_hashcrc.c` | host-test | dispatch; wrap-safe sequence numbers; the node table against a reference list over 2 000 random insert/remove runs; CRC check value `0x29B1`, `0xC782` for `0x31`, bitwise = table, every flipped bit of a packet detected |
| `contrast.h`, `contrast.c`, `test_contrast.c` | host-test | the numbers of the book: slots used by four hash functions for node IDs in steps of 1 … 512; list vs table; removal without a tombstone; probes vs load factor (Table 8.13); what sum8 / Fletcher-16 / CRC-16 miss on 15-byte packets; the birthday numbers (Table L8.1) |
| `birthday.c` | host-run | the design check of Listing 8.4 |
| `lab/` | target | the four labs of the chapter (menu sketch, one file per lab, your turn, PC check) |
| `project_frontend/` | host and target | the chapter project: the packet front end of the gateway, with its host harness, the sketch and the PC sender |

## Build and run

```
gcc -std=c17 -Wall -Wextra -Wconversion -fsanitize=address,undefined test_hashcrc.c hashcrc.c crc16_table.c -o t && ./t
gcc -std=c17 -O2 -Wall -Wextra -fsanitize=address,undefined test_contrast.c contrast.c hashcrc.c crc16_table.c -lm -o tc && ./tc
gcc -std=c17 -Wall -Wextra birthday.c -lm -o b && ./b
arm-none-eabi-gcc -std=c17 -mcpu=cortex-m0plus -mthumb -Os -fstack-usage -ffunction-sections -c hashcrc.c
```

## Measured (GCC 13.2, `-Os`, Cortex-M0+)

| Function | Flash | Stack |
|---|---|---|
| `dispatch` | 24 B | 8 B |
| `hash_mix32` (inline) | 11 instructions + 2 constants (32 B) | 0 B |
| `ht_insert` / `ht_find` / `ht_remove` | 108 B / 80 B / 74 B | 24 B each |
| `seq_is_new` | 20 B | 0 B |
| `sum8` / `fletcher16` | 24 B / 54 B (two `% 255` library calls per byte) | 0 B / 32 B |
| `crc16_ccitt_bitwise` | 56 B | 12 B |
| `crc16_ccitt_table` | 40 B + 512 B `const` table | 12 B |
| `pkt_crc_ok` / `pkt_put_crc` | 60 B / 32 B | 16 B |

The node table uses 32 × 8 + 4 = 260 bytes of RAM.
