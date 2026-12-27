#include "perf.h"

typedef struct { const int *src; int *work; int n; } Ctx;
static void op_sort(void *p)
{
    Ctx *c = p;
    memcpy(c->work, c->src, (size_t)c->n * sizeof *c->work);
    insertion_sort(c->work, c->n);
}

int main(void)
{
    const char *name[] = {"sorted", "reverse", "random"};
    const int n = 1000;
    srand(1);
    printf("Harness demo: insertion sort, n = %d, each timed for >= 0.1 s\n", n);
    for (int o = 0; o < 3; o++) {
        int *a = make_input(n, (Order)o), *w = malloc((size_t)n * sizeof *w);
        if (!w) return 1;
        Ctx c = {a, w, n};
        printf("%-8s first: %d %d %d   time/op: %10.3f us\n", name[o],
               a[0], a[1], a[2], 1e6 * time_per_op(op_sort, &c));
        free(a); free(w);
    }
    return 0;
}
