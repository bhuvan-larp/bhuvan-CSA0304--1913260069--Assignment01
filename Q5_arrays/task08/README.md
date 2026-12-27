# Task 8: When is triplet form smaller?

Full matrix: m * n * w bytes. Triplet form with a header row: 3 (t + 1) w bytes, when rows, columns and values have the same size w.

```
3(t + 1) w < m n w
t < m n / 3 - 1
```

For 100 x 100: t < 3332.33, so triplet form saves memory for t <= 3332, about 33% non-zeros. At t = 3333 it needs 40,008 bytes against 40,000.
