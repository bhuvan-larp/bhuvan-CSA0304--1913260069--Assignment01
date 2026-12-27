#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mess.h"

/* Parse one line. Returns NULL on success, otherwise the reason. */
static const char *parse_line(const char *line, MealRecord *r)
{
    char id[32], name[128], meal[32], qty[32], rate[32], extra[8];
    char *end;
    int got = sscanf(line, "%31s %127s %31s %31s %31s %7s",
                     id, name, meal, qty, rate, extra);
    if (got < 5) return "missing field";
    if (got > 5) return "extra field";
    long v = strtol(id, &end, 10);
    if (*end || v <= 0) return "bad id";
    r->id = (int)v;
    if (strlen(name) >= NAME_LEN) return "name too long";
    strcpy(r->name, name);
    if (strlen(meal) != 1 || !strchr("BLD", meal[0])) return "bad meal type";
    r->meal = meal[0];
    v = strtol(qty, &end, 10);
    if (*end || v < 0) return "bad quantity";
    r->qty = (int)v;
    double d = strtod(rate, &end);
    if (*end || d < 0) return "bad rate";
    r->rate = (float)d;
    return NULL;
}

int db_insert(MealDB *db, const MealRecord *r)
{
    if (db->n == db->cap) {
        size_t cap = db->cap ? db->cap * 2 : 16;
        MealRecord *p = realloc(db->rec, cap * sizeof *p);
        if (!p) return -1;
        db->rec = p;
        db->cap = cap;
    }
    db->rec[db->n++] = *r;
    return 0;
}

int db_load(MealDB *db, const char *path, int verbose)
{
    FILE *f = fopen(path, "r");
    char line[256];
    int lineno = 0;
    memset(db, 0, sizeof *db);
    if (!f) return -1;
    while (fgets(line, sizeof line, f)) {
        MealRecord r;
        lineno++;
        memset(&r, 0, sizeof r);
        if (line[strspn(line, " \t\r\n")] == '\0') continue;   /* blank */
        const char *err = parse_line(line, &r);
        if (err) {
            db->rejected++;
            if (verbose) printf("Line %d rejected: %s\n", lineno, err);
        } else if (db_insert(db, &r) != 0) {
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

void db_free(MealDB *db) { free(db->rec); memset(db, 0, sizeof *db); }

long db_search(const MealDB *db, int id)
{
    for (size_t i = 0; i < db->n; i++)
        if (db->rec[i].id == id) return (long)i;
    return -1;
}

int db_delete(MealDB *db, size_t index)
{
    if (index >= db->n) return -1;
    memmove(&db->rec[index], &db->rec[index + 1],
            (db->n - index - 1) * sizeof db->rec[0]);
    db->n--;
    return 0;
}

void print_records(const MealDB *db)
{
    printf("%-6s %-16s %-4s %4s %8s\n", "ID", "Name", "Meal", "Qty", "Rate");
    for (size_t i = 0; i < db->n; i++) {
        const MealRecord *r = &db->rec[i];
        printf("%-6d %-16s %-4c %4d %8.2f\n",
               r->id, r->name, r->meal, r->qty, r->rate);
    }
}

size_t compute_bills(const MealDB *db, Bill **out)
{
    Bill *b = malloc((db->n ? db->n : 1) * sizeof *b);
    size_t n = 0;
    *out = b;
    if (!b) return 0;
    for (size_t i = 0; i < db->n; i++) {
        const MealRecord *r = &db->rec[i];
        size_t j = 0;
        while (j < n && b[j].id != r->id) j++;
        if (j == n) {
            b[n].id = r->id;
            strcpy(b[n].name, r->name);
            b[n].total = 0;
            n++;
        }
        b[j].total += (double)r->qty * r->rate;
    }
    return n;
}

void print_bills(const Bill *b, size_t n)
{
    size_t best = 0;
    if (n == 0) { printf("No bills: there are no valid records.\n"); return; }
    printf("%-6s %-16s %10s\n", "ID", "Name", "Total");
    for (size_t i = 0; i < n; i++) {
        printf("%-6d %-16s %10.2f\n", b[i].id, b[i].name, b[i].total);
        if (b[i].total > b[best].total) best = i;
    }
    printf("Highest bill: %s (ID %d), Rs %.2f\n",
           b[best].name, b[best].id, b[best].total);
}
