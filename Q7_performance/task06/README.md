# Task 6: O, Omega, Theta

- **f(n) = O(g(n))**: there are constants c > 0 and n0 with f(n) <= c g(n) for all n >= n0 (upper bound).
- **f(n) = Omega(g(n))**: f(n) >= c g(n) for all n >= n0 (lower bound).
- **f(n) = Theta(g(n))**: c1 g(n) <= f(n) <= c2 g(n) for all n >= n0 (tight bound).

**Proof that 3n^2 + 5n + 2 = Theta(n^2).** Take c1 = 3, c2 = 10, n0 = 1.

Lower: for n >= 1, 5n + 2 > 0, so 3n^2 + 5n + 2 >= 3n^2.

Upper: for n >= 1, 5n <= 5n^2 and 2 <= 2n^2, so 3n^2 + 5n + 2 <= 10n^2.

Hence 3n^2 <= 3n^2 + 5n + 2 <= 10n^2 for all n >= 1. Proved.
