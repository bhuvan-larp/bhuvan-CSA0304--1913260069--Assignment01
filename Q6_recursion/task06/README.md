# Task 6: Recurrences

**Factorial:** T(n) = T(n-1) + c, T(1) = d.
Expanding: T(n) = T(n-k) + kc. At k = n-1: T(n) = d + (n-1)c = **O(n)**.

**Hanoi:** T(n) = 2T(n-1) + 1, T(1) = 1.
Expanding: T(n) = 2^k T(n-k) + 2^k - 1. At k = n-1: T(n) = 2^(n-1) + 2^(n-1) - 1 = 2^n - 1 = **O(2^n)**.

**Binary search:** T(n) = T(n/2) + c, T(1) = d.
Expanding: T(n) = T(n/2^k) + kc. At k = log2 n: T(n) = d + c log2 n = **O(log n)**.
