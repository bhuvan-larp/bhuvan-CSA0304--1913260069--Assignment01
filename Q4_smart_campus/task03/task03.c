#include <stdio.h>
#include "campus.h"

int main(int argc, char **argv)
{
    Campus c;
    if (campus_load(&c, "inputs/campus.txt") != 0) return 1;
    const char *b = argc > 1 ? argv[1] : "CSE";
    const char *d = argc > 2 ? argv[2] : "Engineering";

    printf("Adjacency matrix:\n%-11s", "");
    for (int i = 0; i < c.nb; i++) printf("%4.3s", c.name[i]);
    printf("\n");
    for (int i = 0; i < c.nb; i++) {
        printf("%-11s", c.name[i]);
        for (int j = 0; j < c.nb; j++) printf("%4d", c.adj[i][j]);
        printf("\n");
    }
    int i = find(c.name, c.nb, b);
    printf("\nNeighbours of %s:", b);
    for (int j = 0; i >= 0 && j < c.nb; j++)
        if (c.adj[i][j]) printf(" %s", c.name[j]);

    printf("\n\nParent array:\n%5s %-12s %6s\n", "Index", "Dept", "Parent");
    for (int k = 0; k < c.nd; k++)
        printf("%5d %-12s %6d\n", k, c.dept[k], c.parent[k]);
    int p = find(c.dept, c.nd, d);
    printf("\nChildren of %s:", d);
    for (int k = 0; p >= 0 && k < c.nd; k++)
        if (c.parent[k] == p) printf(" %s", c.dept[k]);
    printf("\n");
    return 0;
}
