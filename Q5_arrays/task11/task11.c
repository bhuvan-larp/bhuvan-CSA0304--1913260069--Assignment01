#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 4096
#define RUNS 5
static volatile long long sink;

int main(void)
{
    int *a = malloc((size_t)N * N * sizeof *a);
    if (!a) return 1;
    for (long i = 0; i < (long)N * N; i++) a[i] = (int)(i & 7);
    double t[2];
    for (int order = 0; order < 2; order++) {
        clock_t t0 = clock();
        for (int r = 0; r < RUNS; r++) {
            long long sum = 0;
            for (int x = 0; x < N; x++)
                for (int y = 0; y < N; y++)
                    sum += order == 0 ? a[(long)x * N + y] : a[(long)y * N + x];
            sink = sum;
        }
        t[order] = 1000.0 * (double)(clock() - t0) / CLOCKS_PER_SEC / RUNS;
    }
    printf("%d x %d ints, mean of %d runs\n", N, N, RUNS);
    printf("%-14s %10s\n", "Order", "Time (ms)");
    printf("%-14s %10.2f\n", "Row order", t[0]);
    printf("%-14s %10.2f\n", "Column order", t[1]);
    printf("Column / row = %.2f\n", t[0] > 0 ? t[1] / t[0] : 0);
    free(a);
    return 0;
}
