#include <stdio.h>
#include <stdlib.h>
#include "mess.h"
#include "soa.h"

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "inputs/mess.txt";
    MealDB db;
    Parallel p;
    if (db_load(&db, path, 0) != 0) { perror(path); return 1; }
    if (soa_from_db(&p, &db) != 0) return 1;
    int *ids = malloc((p.n ? p.n : 1) * sizeof *ids);
    double *total = malloc((p.n ? p.n : 1) * sizeof *total);
    if (!ids || !total) return 1;
    size_t n = soa_bills(&p, ids, total), best = 0;
    printf("%-6s %10s\n", "ID", "Total");
    for (size_t i = 0; i < n; i++) {
        printf("%-6d %10.2f\n", ids[i], total[i]);
        if (total[i] > total[best]) best = i;
    }
    if (n) printf("Highest bill: ID %d, Rs %.2f\n", ids[best], total[best]);
    free(ids);
    free(total);
    soa_free(&p);
    db_free(&db);
    return 0;
}
