#ifndef FIB_H
#define FIB_H
#include <string.h>

static unsigned long long calls;
static unsigned long long memo[94];

static inline unsigned long long fib_plain(int n)
{
    calls++;
    return n < 2 ? (unsigned long long)n : fib_plain(n - 1) + fib_plain(n - 2);
}

static inline unsigned long long fib_memo_r(int n)
{
    calls++;
    if (n < 2) return (unsigned long long)n;
    if (memo[n]) return memo[n];
    return memo[n] = fib_memo_r(n - 1) + fib_memo_r(n - 2);
}

static inline unsigned long long fib_memo(int n)
{
    memset(memo, 0, sizeof memo);
    return fib_memo_r(n);
}

static inline unsigned long long fib_iter(int n)   /* calls = loop operations */
{
    unsigned long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        unsigned long long t = a + b;
        a = b;
        b = t;
        calls++;
    }
    return a;
}
#endif
