#ifndef REC_H
#define REC_H

/* n! for 0 <= n <= 20; returns 0 if n is out of range. */
static inline unsigned long long fact(int n)
{
    if (n < 0 || n > 20) return 0;
    if (n <= 1) return 1;
    return (unsigned long long)n * fact(n - 1);
}

static inline long gcd(long a, long b)       /* gcd(0,0) = 0 */
{
    if (b == 0) return a < 0 ? -a : a;
    return gcd(b, a % b);
}

static inline double power_pos(double x, unsigned n)
{
    if (n == 0) return 1.0;
    double h = power_pos(x, n / 2);
    return n % 2 ? h * h * x : h * h;
}

/* Returns 1 and sets *out, or 0 for 0 raised to a negative power. */
static inline int power(double x, int n, double *out)
{
    if (n < 0 && x == 0.0) return 0;
    unsigned m = n < 0 ? 0u - (unsigned)n : (unsigned)n;
    double r = power_pos(x, m);
    *out = n < 0 ? 1.0 / r : r;
    return 1;
}

static inline int bsearch_rec(const int *a, int lo, int hi, int key)
{
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    return a[mid] < key ? bsearch_rec(a, mid + 1, hi, key)
                        : bsearch_rec(a, lo, mid - 1, key);
}
#endif
