#include <stdio.h>
#include <stdlib.h>
#include "fib.h"

int main(int argc, char **argv)
{
    int n = argc > 1 ? atoi(argv[1]) : 10;
    if (n < 0 || n > 40) { printf("use 0 <= n <= 40\n"); return 1; }
    unsigned long long v;
    calls = 0; v = fib_plain(n);
    printf("plain     fib(%d) = %llu, calls = %llu\n", n, v, calls);
    calls = 0; v = fib_memo(n);
    printf("memoised  fib(%d) = %llu, calls = %llu\n", n, v, calls);
    calls = 0; v = fib_iter(n);
    printf("iterative fib(%d) = %llu, loop operations = %llu\n", n, v, calls);
    return 0;
}
