#include <stdio.h>
#include <time.h>
#include "fib.h"

static volatile unsigned long long sink;

/* Repeats until 0.05 s has passed, returns microseconds per call. */
static double time_us(unsigned long long (*f)(int), volatile int n)
{
    long reps = 0;
    clock_t t0 = clock(), t1;
    do {
        for (int k = 0; k < 100 || (n <= 20 && k < 1000); k++) { sink = f(n); reps++; if (n > 20 && f == fib_plain) break; }
        t1 = clock();
    }
    while ((double)(t1 - t0) / CLOCKS_PER_SEC < 0.05);
    return 1e6 * (double)(t1 - t0) / CLOCKS_PER_SEC / (double)reps;
}

int main(void)
{
    FILE *in = fopen("inputs/tests.txt", "r");
    int n;
    if (!in) { perror("inputs/tests.txt"); return 1; }
    printf("%3s %13s %13s %8s %7s %12s %11s %11s\n", "n", "plain calls",
           "2F(n+1)-1", "memo", "iter", "plain us", "memo us", "iter us");
    while (fscanf(in, "%d", &n) == 1 && n >= 1 && n <= 40) {
        unsigned long long p, m, it, theory;
        calls = 0; fib_plain(n); p = calls;
        calls = 0; fib_memo(n);  m = calls;
        calls = 0; fib_iter(n);  it = calls;
        theory = 2 * fib_iter(n + 1) - 1;
        double tp = time_us(fib_plain, n), tm = time_us(fib_memo, n),
               ti = time_us(fib_iter, n);
        printf("%3d %13llu %13llu %8llu %7llu %12.2f %11.3f %11.3f\n",
               n, p, theory, m, it, tp, tm, ti);
    }
    fclose(in);
    printf("Theory: plain 2F(n+1)-1 = O(phi^n), memo 2n-1 = O(n), loop n = O(n)\n");
    return 0;
}
