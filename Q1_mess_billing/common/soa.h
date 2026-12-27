#ifndef SOA_H
#define SOA_H
#include <stdlib.h>
/* Parallel arrays (structure of arrays): only the fields billing needs. */
typedef struct { int *ids; int *qty; float *rate; size_t n; } Parallel;

static inline int soa_from_db(Parallel *p, const MealDB *db)
{
    size_t n = db->n ? db->n : 1;
    p->ids = malloc(n * sizeof *p->ids);
    p->qty = malloc(n * sizeof *p->qty);
    p->rate = malloc(n * sizeof *p->rate);
    p->n = db->n;
    if (!p->ids || !p->qty || !p->rate) return -1;
    for (size_t i = 0; i < db->n; i++) {
        p->ids[i] = db->rec[i].id;
        p->qty[i] = db->rec[i].qty;
        p->rate[i] = db->rec[i].rate;
    }
    return 0;
}

static inline size_t soa_bills(const Parallel *p, int *ids, double *total)
{
    size_t n = 0;
    for (size_t i = 0; i < p->n; i++) {
        size_t j = 0;
        while (j < n && ids[j] != p->ids[i]) j++;
        if (j == n) { ids[n] = p->ids[i]; total[n] = 0; n++; }
        total[j] += (double)p->qty[i] * p->rate[i];
    }
    return n;
}

static inline void soa_free(Parallel *p) { free(p->ids); free(p->qty); free(p->rate); }
#endif
