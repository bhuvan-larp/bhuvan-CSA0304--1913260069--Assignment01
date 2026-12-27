#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mess.h"
#include "soa.h"

#define RUNS 10
#define STUDENTS 200

static volatile double sink;

int main(void)
{
    const size_t sizes[] = {1000, 10000, 100000};
    printf("Mean of %d runs, %d distinct students\n", RUNS, STUDENTS);
    printf("%8s %16s %18s %8s\n", "Records", "Struct (ms)",
           "Parallel (ms)", "Ratio");
    for (int s = 0; s < 3; s++) {
        MealDB db = {0};
        Parallel p;
        srand(42);
        for (size_t i = 0; i < sizes[s]; i++) {
            MealRecord r;
            memset(&r, 0, sizeof r);
            r.id = 1000 + rand() % STUDENTS;
            strcpy(r.name, "student");
            r.meal = "BLD"[rand() % 3];
            r.qty = 1 + rand() % 3;
            r.rate = (float)(30 + rand() % 50);
            if (db_insert(&db, &r) != 0) return 1;
        }
        if (soa_from_db(&p, &db) != 0) return 1;
        int ids[STUDENTS];
        double total[STUDENTS];

        clock_t t0 = clock();
        for (int k = 0; k < RUNS; k++) {
            Bill *b;
            size_t n = compute_bills(&db, &b);
            sink = b[n - 1].total;
            free(b);
        }
        clock_t t1 = clock();
        for (int k = 0; k < RUNS; k++) {
            size_t n = soa_bills(&p, ids, total);
            sink = total[n - 1];
        }
        clock_t t2 = clock();

        double a = 1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC / RUNS;
        double b = 1000.0 * (double)(t2 - t1) / CLOCKS_PER_SEC / RUNS;
        printf("%8zu %16.3f %18.3f %8.2f\n", sizes[s], a, b, b > 0 ? a / b : 0);
        soa_free(&p);
        db_free(&db);
    }
    printf("Ratio = struct time / parallel time\n");
    return 0;
}
