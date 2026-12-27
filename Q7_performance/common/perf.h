#ifndef PERF_H
#define PERF_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static unsigned long long cmps;          /* reset before every run */

static inline int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) {
        cmps++;
        if (a[i] == key) return i;
    }
    return -1;
}

/* One "comparison" = one probe of an element (three-way compare). */
static inline int binary_search(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        cmps++;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

static inline void insertion_sort(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && (cmps++, a[j] > key)) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

static inline void selection_sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) { cmps++; if (a[j] < a[m]) m = j; }
        int t = a[i]; a[i] = a[m]; a[m] = t;
    }
}

/* Register numbers are the even numbers 1000, 1002, ... (distinct). */
typedef enum { SORTED, REVERSED, RANDOM } Order;

static inline unsigned long rnd(void)    /* at least 30 random bits */
{
    return ((unsigned long)rand() << 15) ^ (unsigned long)rand();
}

static inline int *make_input(int n, Order o)
{
    int *a = malloc((size_t)n * sizeof *a);
    if (!a) { fprintf(stderr, "out of memory\n"); exit(1); }
    for (int i = 0; i < n; i++)
        a[i] = 1000 + 2 * (o == REVERSED ? n - 1 - i : i);
    if (o == RANDOM)
        for (int i = n - 1; i > 0; i--) {
            int j = (int)(rnd() % (unsigned long)(i + 1));
            int t = a[i]; a[i] = a[j]; a[j] = t;
        }
    return a;
}

static inline double now(void) { return (double)clock() / CLOCKS_PER_SEC; }

/* Repeats op(ctx) until at least 0.1 s has passed; seconds per operation. */
static inline double time_per_op(void (*op)(void *), void *ctx)
{
    long reps = 0, batch = 1;
    double t0 = now(), el;
    do {
        for (long i = 0; i < batch; i++) op(ctx);
        reps += batch;
        if (batch < 1024) batch *= 2;
        el = now() - t0;
    } while (el < 0.1);
    return el / (double)reps;
}
#endif
