/* Instrumented growth experiment (separate from stack.c so stack.h stays unchanged). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100000
#define RUNS 10

/* We copy by hand (malloc + memcpy + free) so every element copy is real
   and counted; realloc may extend a block in place and hide the copy. */
static int run(int doubling, int use_realloc, long *calls, long long *copied)
{
    size_t cap = 4, n = 0;
    int *a = malloc(cap * sizeof *a);
    if (!a) return -1;
    *calls = 0;
    *copied = 0;
    for (int i = 0; i < N; i++) {
        if (n == cap) {
            size_t nc = doubling ? cap * 2 : cap + 10;
            int *p;
            if (use_realloc) {
                p = realloc(a, nc * sizeof *p);
                if (!p) { free(a); return -1; }
            } else {
                p = malloc(nc * sizeof *p);
                if (!p) { free(a); return -1; }
                memcpy(p, a, n * sizeof *p);
                free(a);
            }
            a = p;
            cap = nc;
            (*calls)++;
            *copied += (long long)n;
        }
        a[n++] = i;
    }
    int last = a[n - 1];
    free(a);
    return last == N - 1 ? 0 : -1;
}

int main(void)
{
    long calls;
    long long copied;
    printf("Pushes: %d, start capacity 4, mean of %d runs\n", N, RUNS);
    printf("%-10s %14s %16s %16s %14s\n", "Growth", "Resize calls",
           "Elements copied", "Time copy (ms)", "realloc (ms)");
    for (int d = 1; d >= 0; d--) {
        double t[2];
        for (int m = 0; m < 2; m++) {
            clock_t t0 = clock();
            for (int r = 0; r < RUNS; r++)
                if (run(d, m, &calls, &copied) != 0) return 1;
            t[m] = 1000.0 * (double)(clock() - t0) / CLOCKS_PER_SEC / RUNS;
        }
        printf("%-10s %14ld %16lld %16.3f %14.3f\n",
               d ? "doubling" : "+10", calls, copied, t[0], t[1]);
    }
    printf("\"Elements copied\" is the worst case, where every resize moves the block.\n");
    return 0;
}
