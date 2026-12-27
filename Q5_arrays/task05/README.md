# Task 5: Address formulas

w = element size, B = base address.

**1-D**, A[L..U]:

```
Loc(A[i]) = B + (i - L) * w
```

**2-D**, A[L1..U1][L2..U2], with m = U1 - L1 + 1 rows and n = U2 - L2 + 1 columns:

```
Row-major    : Loc(A[i][j]) = B + ((i - L1) * n + (j - L2)) * w
Column-major : Loc(A[i][j]) = B + ((j - L2) * m + (i - L1)) * w
```

In row-major order, (i - L1) full rows of n elements come first, then (j - L2) elements of the current row. Column-major is the same argument with columns.

The two orders differ when (i - L1) * n + (j - L2) differs from (j - L2) * m + (i - L1). With p = i - L1 and q = j - L2 this is p(n - 1) != q(m - 1). They agree for the first and last element, for any element when m = 1 or n = 1, and on the diagonal p = q of a square array.
