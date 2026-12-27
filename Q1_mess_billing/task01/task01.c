#include <stdio.h>
#include "mess.h"

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "inputs/mess.txt";
    MealDB db;
    if (db_load(&db, path, 1) != 0) { perror(path); return 1; }
    printf("Records read: %zu, lines rejected: %d\n", db.n, db.rejected);
    db_free(&db);
    return 0;
}
