#include <stdio.h>
#include <stdlib.h>
#include "campus.h"

typedef struct N { const char *s; struct N *next; } N;

int main(void)
{
    Campus c;
    if (campus_load(&c, "inputs/campus.txt") != 0) return 1;

    printf("Array (index order):\n ");
    for (int i = 0; i < c.nb; i++) printf(" %s", c.name[i]);

    N *head = NULL, **tail = &head;
    for (int i = 0; i < c.nb; i++) {
        N *n = malloc(sizeof *n);
        if (!n) return 1;
        n->s = c.name[i];
        n->next = NULL;
        *tail = n;
        tail = &n->next;
    }
    printf("\nSingly linked list (head to tail):\n ");
    for (N *p = head; p; p = p->next) printf(" %s", p->s);
    while (head) { N *n = head->next; free(head); head = n; }

    const char *stack[MAXB];
    int top = 0;
    for (int i = 0; i < c.nb; i++) stack[top++] = c.name[i];
    printf("\nStack (pop order, LIFO):\n ");
    while (top) printf(" %s", stack[--top]);

    const char *queue[MAXB];
    int front = 0, rear = 0;
    for (int i = 0; i < c.nb; i++) queue[rear++] = c.name[i];
    printf("\nQueue (dequeue order, FIFO):\n ");
    while (front < rear) printf(" %s", queue[front++]);
    printf("\n");
    return 0;
}
