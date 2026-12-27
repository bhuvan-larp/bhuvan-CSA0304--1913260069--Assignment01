# Task 7: Amortised cost of growth

**Doubling** (start 4). A resize copies the current elements: 4, 8, 16, ..., 2^k, where 2^k < n.

```
total copies = 4 + 8 + 16 + ... + 2^k  <  2^(k+1)  <  2n
```

So n pushes cost n writes plus fewer than 2n copies: **O(n)** in total and O(1) amortised per push.

**Fixed +10.** Resizes happen at sizes 4, 14, 24, ..., 4 + 10j, with about n/10 resizes.

```
total copies = sum over j = 0..m-1 of (4 + 10j) = 4m + 5m(m-1),   m ~ n/10
             ~ n^2 / 20
```

That is **O(n^2)**. For n = 100,000 it is about 5 x 10^8 copies, against about 1.3 x 10^5 for doubling. Task 11 measures both.
