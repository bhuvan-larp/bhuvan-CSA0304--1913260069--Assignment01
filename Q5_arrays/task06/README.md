# Task 6: Worked address problems

**A[-5..10][3..20], B = 1000, w = 4, find A[2][7].**
Rows m = 10 - (-5) + 1 = 16, columns n = 20 - 3 + 1 = 18, i - L1 = 7, j - L2 = 4.

```
Row-major    : 1000 + (7*18 + 4)*4 = 1000 + 130*4 = 1520
Column-major : 1000 + (4*16 + 7)*4 = 1000 +  71*4 = 1284
```

**A[0..3][0..4][0..5], row-major, B = 500, w = 2, find A[2][3][4].**
Dimension sizes 4, 5, 6.

```
offset = (2*5 + 3)*6 + 4 = 82
Loc    = 500 + 82*2 = 664
```
