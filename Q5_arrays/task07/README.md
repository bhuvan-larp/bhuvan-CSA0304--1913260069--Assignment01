# Task 7: Shift counts

Positions are counted from 0. Each position is assumed equally likely for the average.

| Operation | Shifts at position k | Best | Worst | Average |
|---|---|---|---|---|
| Insert (k = 0..n) | n - k | 0 (at end) | n (at front) | n/2 |
| Delete (k = 0..n-1) | n - 1 - k | 0 (last) | n - 1 (first) | (n - 1)/2 |

Insert average: (0 + 1 + ... + n) / (n + 1) = n/2.
Delete average: (0 + 1 + ... + (n-1)) / n = (n - 1)/2.
