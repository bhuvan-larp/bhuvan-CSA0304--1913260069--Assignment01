/* Linked-list implementation of the same stack.h. */
#include <stdlib.h>
#include "stack.h"

typedef struct Node { int value; struct Node *next; } Node;
struct Stack { Node *head; size_t size; };

Stack *st_create(void)
{
    Stack *s = malloc(sizeof *s);
    if (s) { s->head = NULL; s->size = 0; }
    return s;
}

void st_destroy(Stack *s)
{
    if (!s) return;
    while (s->head) {
        Node *n = s->head;
        s->head = n->next;
        free(n);
    }
    free(s);
}

StStatus st_push(Stack *s, int value)
{
    if (!s) return ST_NULL;
    Node *n = malloc(sizeof *n);
    if (!n) return ST_NOMEM;
    n->value = value;
    n->next = s->head;
    s->head = n;
    s->size++;
    return ST_OK;
}

StStatus st_pop(Stack *s, int *out)
{
    if (!s || !out) return ST_NULL;
    if (!s->head) return ST_EMPTY;
    Node *n = s->head;
    *out = n->value;
    s->head = n->next;
    free(n);
    s->size--;
    return ST_OK;
}

StStatus st_peek(const Stack *s, int *out)
{
    if (!s || !out) return ST_NULL;
    if (!s->head) return ST_EMPTY;
    *out = s->head->value;
    return ST_OK;
}

size_t st_size(const Stack *s) { return s ? s->size : 0; }
int st_is_empty(const Stack *s) { return st_size(s) == 0; }
