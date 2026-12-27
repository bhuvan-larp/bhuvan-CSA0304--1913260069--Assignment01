#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "insert.h"

#define RUNS 10
static volatile long long sink;

int main(void)
{
    const int sizes[] = {100000, 1000000};
    printf("Traversal (sum of all elements), mean of %d runs\n", RUNS);
    printf("%9s %12s %12s %10s\n", "Elements", "Array (ms)", "List (ms)", "List/Array");
    for (int s = 0; s < 2; s++) {
        int n = sizes[s];
        int *a = malloc((size_t)n * sizeof *a);
        Node *h = NULL, **tail = &h;
        if (!a) return 1;
        for (int i = 0; i < n; i++) {
            a[i] = i;
            Node *p = malloc(sizeof *p);
            if (!p) return 1;
            p->v = i;
            p->next = NULL;
            *tail = p;
            tail = &p->next;
        }
        clock_t t0 = clock();
        for (int r = 0; r < RUNS; r++) {
            long long sum = 0;
            for (int i = 0; i < n; i++) sum += a[i];
            sink = sum;
        }
        clock_t t1 = clock();
        for (int r = 0; r < RUNS; r++) {
            long long sum = 0;
            for (Node *p = h; p; p = p->next) sum += p->v;
            sink = sum;
        }
        clock_t t2 = clock();
        double ta = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC / RUNS;
        double tl = 1000.0 * (double)(t2 - t1) / CLOCKS_PER_SEC / RUNS;
        printf("%9d %12.3f %12.3f %10.2f\n", n, ta, tl, ta > 0 ? tl / ta : 0);
        free(a);
        list_free(h);
    }
    return 0;
}
