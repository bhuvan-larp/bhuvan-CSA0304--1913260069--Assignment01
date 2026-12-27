#include <stdio.h>
#include "rec.h"

static unsigned long long fact_tail(int n, unsigned long long acc)
{
    return n <= 1 ? acc : fact_tail(n - 1, acc * (unsigned long long)n);
}

static unsigned long long fact_loop(int n)
{
    unsigned long long acc = 1;
    while (n > 1) acc *= (unsigned long long)n--;
    return acc;
}

int main(void)
{
    printf("%3s %22s %22s %22s\n", "n", "recursive", "tail-recursive", "loop");
    for (int n = 0; n <= 20; n += 5)
        printf("%3d %22llu %22llu %22llu\n", n, fact(n), fact_tail(n, 1), fact_loop(n));
    return 0;
}
