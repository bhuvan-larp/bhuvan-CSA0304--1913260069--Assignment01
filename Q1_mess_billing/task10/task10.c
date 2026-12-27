#include <stdio.h>
#include <stdlib.h>
#include "mess.h"

int main(void)
{
    const char *cases[][2] = {
        {"Empty file",        "inputs/t_empty.txt"},
        {"Missing field",     "inputs/t_missing.txt"},
        {"Quantity 0",        "inputs/t_qty0.txt"},
        {"Negative rate",     "inputs/t_negrate.txt"},
        {"40-character name", "inputs/t_longname.txt"},
    };
    for (int i = 0; i < 5; i++) {
        MealDB db;
        Bill *b;
        printf("=== %s (%s) ===\n", cases[i][0], cases[i][1]);
        if (db_load(&db, cases[i][1], 1) != 0) { perror(cases[i][1]); return 1; }
        printf("Read %zu, rejected %d\n", db.n, db.rejected);
        size_t n = compute_bills(&db, &b);
        print_bills(b, n);
        printf("\n");
        free(b);
        db_free(&db);
    }
    return 0;
}
