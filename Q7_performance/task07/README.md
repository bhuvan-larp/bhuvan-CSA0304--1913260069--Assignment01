# Task 7: Best, average and worst cases

| Algorithm | Best (input) | Average (input) | Worst (input) |
|---|---|---|---|
| Linear search | 1 (key is first) | (n+1)/2 (key equally likely anywhere) | n (key last or absent) |
| Binary search | 1 (key at middle) | about log2 n - 1 (successful, uniform) | floor(log2 n) + 1 (key absent beyond an end) |
| Insertion sort | n - 1 (already sorted) | about n^2/4 (random order) | n(n-1)/2 (reverse sorted) |
| Selection sort | n(n-1)/2 | n(n-1)/2 | n(n-1)/2 (input makes no difference) |

**Linear, average:** (1 + 2 + ... + n)/n = (n+1)/2.
**Binary:** probe k can find at most 2^(k-1) elements, so the depth is at most floor(log2 n) + 1, and most elements are on the last two levels.
**Insertion, average:** element i is compared about i/2 times, so the sum is about n^2/4.

In the Task 9 table the bracket for the binary average is floor(log2 n), a rough estimate; the measured mean differs from it by less than one probe.
