#include "perf.h"

#define RUNS 5

int main(void)
{
    const int sizes[] = {5000, 10000, 20000, 40000};
    FILE *csv = fopen("task10/times.csv", "w");
    if (!csv) { perror("task10/times.csv"); return 1; }
    fprintf(csv, "n,insertion_ms,selection_ms\n");
    srand(2);
    printf("Random input, mean of %d runs\n", RUNS);
    printf("%7s %18s %18s\n", "n", "Insertion (ms)", "Selection (ms)");
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        int *a = make_input(n, RANDOM), *w = malloc((size_t)n * sizeof *w);
        double t[2] = {0, 0};
        if (!w) return 1;
        for (int r = 0; r < RUNS; r++)
            for (int alg = 0; alg < 2; alg++) {
                memcpy(w, a, (size_t)n * sizeof *w);
                double t0 = now();
                if (alg == 0) insertion_sort(w, n); else selection_sort(w, n);
                t[alg] += now() - t0;
                if (w[0] > w[n - 1]) return 1;
            }
        printf("%7d %18.2f %18.2f\n", n, 1000 * t[0] / RUNS, 1000 * t[1] / RUNS);
        fprintf(csv, "%d,%.3f,%.3f\n", n, 1000 * t[0] / RUNS, 1000 * t[1] / RUNS);
        free(a); free(w);
    }
    fclose(csv);
    return 0;
}
