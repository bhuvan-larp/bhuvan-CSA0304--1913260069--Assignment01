#include "perf.h"

typedef struct { int *a, *w, n; unsigned k; } Ctx;
static volatile int sink;

static void op_linear(void *p) { Ctx *c = p; sink = linear_search(c->a, c->n, -1); }

static void op_binary(void *p)     /* 1000 searches per operation */
{
    Ctx *c = p;
    for (int i = 0; i < 1000; i++) {
        c->k = c->k * 1103515245u + 12345u;
        sink = binary_search(c->a, c->n, 1001 + 2 * (int)(c->k % (unsigned)c->n));
    }
}

static void op_insert(void *p)
{
    Ctx *c = p;
    memcpy(c->w, c->a, (size_t)c->n * sizeof *c->w);
    insertion_sort(c->w, c->n);
    sink = c->w[0];
}

static double run(void (*op)(void *), Order o, int n)
{
    Ctx c = {make_input(n, o), malloc((size_t)n * sizeof(int)), n, 1u};
    if (!c.w) exit(1);
    double t = time_per_op(op, &c);
    free(c.a); free(c.w);
    return t;
}

static void table(const char *name, void (*op)(void *), Order o, int n0,
                  double per, const char *expect)
{
    printf("\n%s (expected T(2n)/T(n): %s)\n", name, expect);
    printf("%9s %16s %10s\n", "n", "T(n) (us)", "T(2n)/T(n)");
    double prev = 0;
    for (int n = n0, i = 0; i < 4; i++, n *= 2) {
        double t = run(op, o, n) / per;
        if (i == 0) printf("%9d %16.4f %10s\n", n, 1e6 * t, "-");
        else printf("%9d %16.4f %10.2f\n", n, 1e6 * t, t / prev);
        prev = t;
    }
}

int main(void)
{
    srand(4);
    table("Linear search, absent key", op_linear, SORTED, 100000, 1, "about 2");
    table("Binary search, absent keys", op_binary, SORTED, 100000, 1000, "about 1");
    table("Insertion sort, random input", op_insert, RANDOM, 2000, 1, "about 4");
    return 0;
}
