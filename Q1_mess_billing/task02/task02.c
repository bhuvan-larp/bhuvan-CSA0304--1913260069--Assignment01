#include <stdio.h>
#include <stdlib.h>
#include "mess.h"

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "inputs/mess.txt";
    MealDB db;
    Bill *b;
    if (db_load(&db, path, 0) != 0) { perror(path); return 1; }
    printf("--- Raw records (data) ---\n");
    print_records(&db);
    printf("\n--- Bills (information) ---\n");
    size_t n = compute_bills(&db, &b);
    print_bills(b, n);
    free(b);
    db_free(&db);
    return 0;
}
