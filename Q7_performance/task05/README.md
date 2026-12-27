# Task 5: Frequency-count derivations

Counting executions of the innermost statement:

| Fragment | Count | Order |
|---|---|---|
| (a) single loop | n | Theta(n) |
| (b) two nested loops to n | n * n = n^2 | Theta(n^2) |
| (c) i *= 2 while i < n | i = 1, 2, 4, ..., so ceil(log2 n) | Theta(log n) |
| (d) inner loop to i | 0 + 1 + ... + (n-1) = n(n-1)/2 | Theta(n^2) |

Including loop tests: (a) has n + 1 tests and n body runs, so T(n) = 2n + 1 (plus initialisation), still Theta(n). The same reasoning leaves the other orders unchanged.
