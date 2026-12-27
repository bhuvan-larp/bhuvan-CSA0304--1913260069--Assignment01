#ifndef ARRAYS_H
#define ARRAYS_H
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* 1-D operations: each returns the number of shifts or swaps (-1 = error). */
static inline long ins_at(int *a, int *n, int cap, int pos, int x)
{
    long s = 0;
    if (*n >= cap || pos < 0 || pos > *n) return -1;
    for (int i = *n; i > pos; i--, s++) a[i] = a[i - 1];
    a[pos] = x;
    (*n)++;
    return s;
}

static inline long del_at(int *a, int *n, int pos)
{
    long s = 0;
    if (pos < 0 || pos >= *n) return -1;
    for (int i = pos; i < *n - 1; i++, s++) a[i] = a[i + 1];
    (*n)--;
    return s;
}

static inline int lin_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key) return i;
    return -1;
}

static inline long reverse(int *a, int n)
{
    long s = 0;
    for (int i = 0, j = n - 1; i < j; i++, j--, s++) {
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }
    return s;
}

/* Address of A[i][j], bounds lr..ur and lc..uc, element size w. */
static inline uintptr_t loc_row(uintptr_t base, long i, long j,
                                long lr, long ur, long lc, long uc, size_t w)
{
    (void)ur;
    return base + (uintptr_t)(((i - lr) * (uc - lc + 1) + (j - lc)) * (long)w);
}

static inline uintptr_t loc_col(uintptr_t base, long i, long j,
                                long lr, long ur, long lc, long uc, size_t w)
{
    (void)uc;
    return base + (uintptr_t)(((j - lc) * (ur - lr + 1) + (i - lr)) * (long)w);
}

/* Sparse matrix in triplet form. */
typedef struct { int r, c, v; } Trip;
typedef struct { int rows, cols, n; Trip *t; } Sparse;

static inline int sp_from_full(Sparse *s, const int *full, int rows, int cols)
{
    int nz = 0;
    for (long i = 0; i < (long)rows * cols; i++) nz += full[i] != 0;
    s->rows = rows; s->cols = cols; s->n = 0;
    s->t = malloc((size_t)(nz ? nz : 1) * sizeof *s->t);
    if (!s->t) return -1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (full[(long)i * cols + j])
                s->t[s->n++] = (Trip){i, j, full[(long)i * cols + j]};
    return 0;
}

/* Fast transpose: O(cols + n), result stays sorted by row then column. */
static inline int sp_transpose(const Sparse *a, Sparse *b)
{
    int *pos = calloc((size_t)a->cols + 1, sizeof *pos);
    b->rows = a->cols; b->cols = a->rows; b->n = a->n;
    b->t = malloc((size_t)(a->n ? a->n : 1) * sizeof *b->t);
    if (!pos || !b->t) { free(pos); free(b->t); return -1; }
    for (int i = 0; i < a->n; i++) pos[a->t[i].c + 1]++;
    for (int c = 1; c <= a->cols; c++) pos[c] += pos[c - 1];
    for (int i = 0; i < a->n; i++)
        b->t[pos[a->t[i].c]++] = (Trip){a->t[i].c, a->t[i].r, a->t[i].v};
    free(pos);
    return 0;
}

static inline void sp_to_full(const Sparse *s, int *full)
{
    for (long i = 0; i < (long)s->rows * s->cols; i++) full[i] = 0;
    for (int i = 0; i < s->n; i++)
        full[(long)s->t[i].r * s->cols + s->t[i].c] = s->t[i].v;
}
#endif
