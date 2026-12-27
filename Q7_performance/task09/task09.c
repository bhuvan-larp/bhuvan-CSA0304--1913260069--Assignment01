#include "perf.h"

int main(void)
{
    srand(1);
    printf("Measured comparisons, with theory in brackets.\n");
    for (int n = 10; n <= 10000; n *= 10) {
        int *s = make_input(n, SORTED), *rv = make_input(n, REVERSED);
        int *r = make_input(n, RANDOM), *w = malloc((size_t)n * sizeof *w);
        size_t bytes = (size_t)n * sizeof *w;
        unsigned long long best, worst, avg = 0;
        int lg = 0;
        double nn = n;
        if (!w) return 1;
        for (int m = n; m > 1; m /= 2) lg++;
        printf("\nn = %d\n%-16s %22s %26s %22s\n", n, "Algorithm",
               "Best", "Average", "Worst");

        cmps = 0; linear_search(s, n, s[0]); best = cmps;
        cmps = 0; linear_search(s, n, -1); worst = cmps;
        cmps = 0; for (int i = 0; i < n; i++) linear_search(s, n, s[i]);
        printf("%-16s %12llu [%7d] %14.1f [%9.1f] %12llu [%7d]\n", "linear search",
               best, 1, (double)cmps / n, (nn + 1) / 2, worst, n);

        cmps = 0; binary_search(s, n, s[(n - 1) / 2]); best = cmps;
        cmps = 0; binary_search(s, n, s[n - 1] + 1); worst = cmps;
        cmps = 0; for (int i = 0; i < n; i++) binary_search(s, n, s[i]);
        printf("%-16s %12llu [%7d] %14.1f [%9d] %12llu [%7d]\n", "binary search",
               best, 1, (double)cmps / n, lg, worst, lg + 1);

        memcpy(w, s, bytes); cmps = 0; insertion_sort(w, n); best = cmps;
        memcpy(w, rv, bytes); cmps = 0; insertion_sort(w, n); worst = cmps;
        for (int t = 0; t < 5; t++) {
            int *x = make_input(n, RANDOM);
            cmps = 0; insertion_sort(x, n); avg += cmps;
            free(x);
        }
        printf("%-16s %12llu [%7d] %14.1f [%9.0f] %12llu [%7.0f]\n", "insertion sort",
               best, n - 1, (double)avg / 5, nn * nn / 4, worst, nn * (nn - 1) / 2);

        memcpy(w, s, bytes); cmps = 0; selection_sort(w, n); best = cmps;
        memcpy(w, rv, bytes); cmps = 0; selection_sort(w, n); worst = cmps;
        memcpy(w, r, bytes); cmps = 0; selection_sort(w, n);
        printf("%-16s %12llu [%7.0f] %14.1f [%9.0f] %12llu [%7.0f]\n", "selection sort",
               best, nn * (nn - 1) / 2, (double)cmps, nn * (nn - 1) / 2,
               worst, nn * (nn - 1) / 2);
        free(s); free(rv); free(r); free(w);
    }
    return 0;
}
