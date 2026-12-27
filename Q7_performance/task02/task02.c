#include <stdio.h>

int main(void)
{
    printf("%6s %10s %12s %14s %18s\n", "n", "(a) n", "(b) n^2",
           "(c) i*=2", "(d) triangular");
    for (long n = 10; n <= 1000; n *= 10) {
        long a = 0, b = 0, c = 0, d = 0;
        for (long i = 0; i < n; i++) a++;
        for (long i = 0; i < n; i++)
            for (long j = 0; j < n; j++) b++;
        for (long i = 1; i < n; i *= 2) c++;
        for (long i = 0; i < n; i++)
            for (long j = 0; j < i; j++) d++;
        printf("%6ld %10ld %12ld %14ld %18ld\n", n, a, b, c, d);
    }
    return 0;
}
