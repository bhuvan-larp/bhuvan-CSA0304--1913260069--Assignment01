#ifndef MESS_H
#define MESS_H
#include <stddef.h>

#define NAME_LEN 30

typedef struct {
    int id;
    char name[NAME_LEN];
    char meal;          /* B, L or D */
    int qty;
    float rate;
} MealRecord;

typedef struct { MealRecord *rec; size_t n, cap; int rejected; } MealDB;
typedef struct { int id; char name[NAME_LEN]; double total; } Bill;

int  db_load(MealDB *db, const char *path, int verbose);   /* 0 ok, -1 cannot open */
void db_free(MealDB *db);
int  db_insert(MealDB *db, const MealRecord *r);           /* 0 ok, -1 no memory */
long db_search(const MealDB *db, int id);                  /* index or -1 */
int  db_delete(MealDB *db, size_t index);                  /* 0 ok, -1 bad index */
void print_records(const MealDB *db);
size_t compute_bills(const MealDB *db, Bill **out);        /* number of students */
void print_bills(const Bill *b, size_t n);
#endif
