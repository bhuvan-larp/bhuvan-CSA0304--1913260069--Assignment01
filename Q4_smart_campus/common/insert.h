#ifndef INSERT_H
#define INSERT_H
#include <stdlib.h>

typedef struct Node { int v; struct Node *next; } Node;

/* Insert x at pos (0..*n). Returns element shifts, or -1 on error. */
static inline long arr_insert(int *a, int *n, int cap, int pos, int x)
{
    long shifts = 0;
    if (*n >= cap || pos < 0 || pos > *n) return -1;
    for (int i = *n; i > pos; i--) { a[i] = a[i - 1]; shifts++; }
    a[pos] = x;
    (*n)++;
    return shifts;
}

/* Insert x at pos. Returns node hops needed to reach position pos-1, or -1. */
static inline long list_insert(Node **head, int pos, int x)
{
    Node *nn = malloc(sizeof *nn), *p = *head;
    long hops = 0;
    if (!nn || pos < 0) { free(nn); return -1; }
    nn->v = x;
    if (pos == 0) { nn->next = *head; *head = nn; return 0; }
    for (int i = 0; i < pos - 1 && p; i++) { p = p->next; hops++; }
    if (!p) { free(nn); return -1; }
    nn->next = p->next;
    p->next = nn;
    return hops;
}

static inline void list_free(Node *h)
{
    while (h) { Node *n = h->next; free(h); h = n; }
}
#endif
