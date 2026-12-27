#include "perf.h"

#define N 50000
#define Q 20000

static int cmp_int(const void *x, const void *y)
{
    int a = *(const int *)x, b = *(const int *)y;
    return (a > b) - (a < b);
}

int main(void)
{
    srand(8);
    int *a = make_input(N, RANDOM), *w = malloc(N * sizeof *w);
    int *keys = malloc(Q * sizeof *keys);
    if (!w || !keys) return 1;
    for (int i = 0; i < Q; i++) keys[i] = 1000 + (int)(rnd() % (2UL * N));
    const char *name[] = {"(a) linear search each time",
                          "(b) insertion sort + binary",
                          "(c) qsort + binary search"};
    double total[3];
    long found[3];
    printf("n = %d records, Q = %d look-ups\n", N, Q);
    printf("%-30s %12s %14s %13s %8s\n", "Method", "Sort (ms)",
           "Lookups (ms)", "Total (ms)", "Found");
    for (int m = 0; m < 3; m++) {
        memcpy(w, a, N * sizeof *w);
        double t0 = now();
        if (m == 1) insertion_sort(w, N);
        if (m == 2) qsort(w, N, sizeof *w, cmp_int);
        double t1 = now();
        found[m] = 0;
        for (int i = 0; i < Q; i++)
            found[m] += (m == 0 ? linear_search(w, N, keys[i])
                                : binary_search(w, N, keys[i])) >= 0;
        double t2 = now();
        total[m] = 1000 * (t2 - t0);
        printf("%-30s %12.2f %14.2f %13.2f %8ld\n", name[m],
               1000 * (t1 - t0), 1000 * (t2 - t1), total[m], found[m]);
    }
    int best = 0;
    for (int m = 1; m < 3; m++) if (total[m] < total[best]) best = m;
    printf("\nFound counts agree: %s\n",
           found[0] == found[1] && found[1] == found[2] ? "yes" : "NO");
    printf("Recommendation: %s is fastest in this run (%.2f ms).\n",
           name[best], total[best]);
    if (total[best] > 0)
        printf("Linear search took %.0f times as long.\n", total[0] / total[best]);
    free(a); free(w); free(keys);
    return 0;
}
