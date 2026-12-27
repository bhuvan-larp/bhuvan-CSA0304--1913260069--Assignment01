#include <stdio.h>
#include "mess.h"

int main(void)
{
    const char *files[] = {"inputs/mess_10.txt", "inputs/mess_1000.txt",
                           "inputs/mess_10000.txt"};
    size_t soa_each = sizeof(int) + sizeof(int) + sizeof(float);
    printf("%-22s %8s %9s %12s %14s\n", "File", "Read", "Rejected",
           "Struct bytes", "Parallel bytes");
    for (int i = 0; i < 3; i++) {
        MealDB db;
        if (db_load(&db, files[i], 0) != 0) { perror(files[i]); return 1; }
        printf("%-22s %8zu %9d %12zu %14zu\n", files[i], db.n, db.rejected,
               db.n * sizeof(MealRecord), db.n * soa_each);
        db_free(&db);
    }
    printf("\nBytes per record: struct %zu, parallel (id, qty, rate) %zu\n",
           sizeof(MealRecord), soa_each);
    printf("Note: the parallel layout does not store name or meal.\n");
    return 0;
}
