/* usage: task11 plain|tail n     (a crash is the result being measured) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long long sum_plain(long n)
{
    if (n == 0) return 0;
    return n + sum_plain(n - 1);
}

static long long sum_tail(long n, long long acc)
{
    if (n == 0) return acc;
    return sum_tail(n - 1, acc + n);
}

int main(int argc, char **argv)
{
    if (argc != 3) { fprintf(stderr, "usage: %s plain|tail n\n", argv[0]); return 2; }
    long n = atol(argv[2]);
    long long s = strcmp(argv[1], "tail") == 0 ? sum_tail(n, 0) : sum_plain(n);
    printf("sum(1..%ld) = %lld\n", n, s);
    return 0;
}
