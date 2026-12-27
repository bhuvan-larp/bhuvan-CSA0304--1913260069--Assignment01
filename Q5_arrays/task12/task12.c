#include <time.h>
#include "arrays.h"

#define N 100
#define REPS 2000

static void full_transpose(const int *in, int *out)
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) out[j * N + i] = in[i * N + j];
}

/* Calling through a volatile pointer stops the compiler removing the work. */
static void (*volatile transpose_fn)(const int *, int *) = full_transpose;
static volatile int sink;

int main(void)
{
    const int pct[] = {1, 5, 10, 30, 40};
    static int full[N * N], tr[N * N];
    size_t full_bytes = sizeof full;
    printf("%d x %d grid, transpose time is the mean of %d repeats\n", N, N, REPS);
    printf("%4s %6s %11s %13s %13s %15s %s\n", "%", "t", "Full bytes",
           "Triplet bytes", "Full (us)", "Triplet (us)", "Smaller");
    srand(9);
    for (int k = 0; k < 5; k++) {
        int want = N * N * pct[k] / 100, have = 0;
        for (int i = 0; i < N * N; i++) full[i] = 0;
        while (have < want) {
            int c = rand() % (N * N);
            if (!full[c]) { full[c] = 1 + rand() % 9; have++; }
        }
        Sparse a;
        if (sp_from_full(&a, full, N, N)) return 1;
        size_t trip_bytes = (size_t)(a.n + 1) * sizeof(Trip);  /* + header row */
        clock_t t0 = clock();
        for (int r = 0; r < REPS; r++) {
            transpose_fn(full, tr);
            sink = tr[r % (N * N)];
        }
        clock_t t1 = clock();
        for (int r = 0; r < REPS; r++) {
            Sparse b;
            if (sp_transpose(&a, &b)) return 1;
            sink = b.t[r % b.n].v;
            free(b.t);
        }
        clock_t t2 = clock();
        double f = 1e6 * (double)(t1 - t0) / CLOCKS_PER_SEC / REPS;
        double s = 1e6 * (double)(t2 - t1) / CLOCKS_PER_SEC / REPS;
        printf("%4d %6d %11zu %13zu %13.2f %15.2f %s\n", pct[k], a.n,
               full_bytes, trip_bytes, f, s,
               trip_bytes < full_bytes ? "triplet" : "full");
        free(a.t);
    }
    printf("\nBreak-even: 3(t+1) < %d, so t <= %d (about %.2f%% non-zeros)\n",
           N * N, N * N / 3 - 1, 100.0 * (N * N / 3 - 1) / (N * N));
    return 0;
}
