# Task 7: Stack space

Stack space = maximum depth x frame size. The frame size depends on the compiler and flags; `task07.c` measures one small function at -O0 (see output).

| Function | Maximum depth | Space |
|---|---|---|
| fact(n) | n | O(n) |
| gcd(a, b) | O(log min(a, b)) | O(log n) |
| power(x, n) | floor(log2 n) + 2 | O(log n) |
| binary search | floor(log2 n) + 2 | O(log n) |
| fib plain | n | O(n), although time is exponential |
| fib memo | n | O(n) stack plus O(n) table |
| fib iterative | 1 | O(1) |
| hanoi(n) | n + 1 | O(n) |
| fact_tail at -O0 | n | O(n) |
| fact_loop | 1 | O(1) |
