#ifndef CAMPUS_H
#define CAMPUS_H
#include <stdio.h>
#include <string.h>

#define MAXB 8
#define MAXD 16
#define LEN 20

typedef struct {
    char name[MAXB][LEN];
    int nb;
    int adj[MAXB][MAXB];
    char dept[MAXD][LEN];
    int parent[MAXD];
    int nd;
} Campus;

static inline int find(char a[][LEN], int n, const char *s)
{
    for (int i = 0; i < n; i++)
        if (strcmp(a[i], s) == 0) return i;
    return -1;
}

static inline int campus_load(Campus *c, const char *path)
{
    FILE *f = fopen(path, "r");
    char a[LEN], b[LEN];
    int m, n;
    memset(c, 0, sizeof *c);
    if (!f) return -1;
    if (fscanf(f, " BUILDINGS %d", &n) != 1 || n < 1 || n > MAXB) goto bad;
    for (; c->nb < n; c->nb++)
        if (fscanf(f, "%19s", c->name[c->nb]) != 1) goto bad;
    if (fscanf(f, " EDGES %d", &m) != 1) goto bad;
    while (m-- > 0) {
        if (fscanf(f, "%19s %19s", a, b) != 2) goto bad;
        int i = find(c->name, c->nb, a), j = find(c->name, c->nb, b);
        if (i < 0 || j < 0) goto bad;
        c->adj[i][j] = c->adj[j][i] = 1;
    }
    if (fscanf(f, " DEPTS %d", &n) != 1 || n < 1 || n > MAXD) goto bad;
    for (; c->nd < n; c->nd++) {
        if (fscanf(f, "%19s %19s", a, b) != 2) goto bad;
        strcpy(c->dept[c->nd], a);
        c->parent[c->nd] = strcmp(b, "-1") == 0 ? -1 : find(c->dept, c->nd, b);
    }
    fclose(f);
    return 0;
bad:
    fclose(f);
    return -1;
}
#endif
