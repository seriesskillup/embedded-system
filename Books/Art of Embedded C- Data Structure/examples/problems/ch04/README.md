# Chapter 4 — practice problems

| ID | Level | Section | Problem |
|---|---|---|---|
| P4.01 | E | §4.2 | [Packets per node since the last report](P4.01_node_counts/README.md) |
| P4.02 | M | §4.2 | [Replay a race on the packet counter](P4.02_replay_race/README.md) |
| P4.03 | E | §4.3 | [Read the 64-bit byte total](P4.03_byte_total64/README.md) |
| P4.04 | M | §4.3 | [Extend a 16-bit timer to 32 bits](P4.04_timer_extend/README.md) |
| P4.05 | E | §4.4 | [A consistent copy with a sequence counter](P4.05_seq_snapshot/README.md) |
| P4.06 | M | §4.4 | [The longest time with interrupts off](P4.06_irq_off_time/README.md) |
| P4.07 | E | §4.5 | [Hand over a pair of readings](P4.07_adc_mailbox/README.md) |
| P4.08 | M | §4.5 | [Check the ownership table](P4.08_ownership_check/README.md) |

The problems with an interrupt (P4.03–P4.05) read every shared word with `rd()`: the test runs the interrupt
inside `rd()`, at every position in turn, as a real interrupt may come between any two instructions.
P4.09–P4.10 are FW problems (on the board); their statements are in the chapter (§4.6) and their answers in the Lab Manual.
