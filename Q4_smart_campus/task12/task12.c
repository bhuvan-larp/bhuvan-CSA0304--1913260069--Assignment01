#include <stdio.h>
#include <stdlib.h>

#define V 100
#define E 300

typedef struct Adj { int to; struct Adj *next; } Adj;

static size_t bytes;                       /* requested from malloc */
static void *xalloc(size_t n)
{
    void *p = calloc(1, n);
    if (!p) exit(1);
    bytes += n;
    return p;
}

int main(void)
{
    bytes = 0;
    int (*m)[V] = xalloc(V * sizeof *m);
    size_t matrix = bytes;

    bytes = 0;
    Adj **list = xalloc(V * sizeof *list);
    int edges = 0;
    srand(5);
    while (edges < E) {
        int a = rand() % V, b = rand() % V;
        if (a == b || m[a][b]) continue;
        m[a][b] = m[b][a] = 1;
        for (int k = 0; k < 2; k++) {
            int from = k ? b : a, to = k ? a : b;
            Adj *n = xalloc(sizeof *n);
            n->to = to;
            n->next = list[from];
            list[from] = n;
        }
        edges++;
    }
    printf("V = %d, E = %d (undirected)\n", V, E);
    printf("sizeof(int) = %zu, sizeof(pointer) = %zu, sizeof(Adj) = %zu\n\n",
           sizeof(int), sizeof(void *), sizeof(Adj));
    printf("%-18s %-28s %8s\n", "Structure", "Formula", "Bytes");
    printf("%-18s %-28s %8zu\n", "Matrix (int)", "V*V*sizeof(int)", matrix);
    printf("%-18s %-28s %8zu\n", "Matrix (char)", "V*V*1 (computed)", (size_t)V * V);
    printf("%-18s %-28s %8zu\n", "Adjacency list", "V*ptr + 2E*sizeof(Adj)", bytes);

    for (int i = 0; i < V; i++)
        while (list[i]) { Adj *n = list[i]->next; free(list[i]); list[i] = n; }
    free(list);
    free(m);
    return 0;
}
