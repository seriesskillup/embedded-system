# P3.07 (E) — Find a calibration point

Chapter 3, §3.4. Level: **Easy**.

**The situation.** The NTC lookup table of the gateway stores the ADC values of its points, sorted (§3.4). The service tool asks: is this ADC value one of the points, and at which index?

**Your task.** Complete `find_u16`. Return the index of the first element equal to `key`, or −1 if `key` is not in the sorted array. The time must be O(log n).

**Example.** `{10, 20, 30, 30, 40}`: key 30 → 2; key 25 → −1.

**Hint.** The lower bound (§3.1.2), then one check: is `lo < n` and `a[lo] == key`?

```c
int32_t find_u16(const uint16_t *a, size_t n, uint16_t key);
```

## Run the tests

```sh
gcc -std=c17 -Wall -Wextra test.c solve.c -o t && ./t
```

Write your code in `solve.c`. At the start the tests fail; they pass when your function is right.
In an online compiler, put `problem.h`, `solve.c`, `test.c` and `../../common/check.h` in one project
(and change the include of `check.h` to `"check.h"`).

A sample answer is in `../answers/P3.07_find_point.c`. Try the problem first.
