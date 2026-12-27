#include <stdlib.h>
#include "stack.h"

struct Stack { int *data; size_t top; size_t capacity; };  /* top = count */

Stack *st_create(void)
{
    Stack *s = malloc(sizeof *s);
    if (!s) return NULL;
    s->capacity = 4;
    s->top = 0;
    s->data = malloc(s->capacity * sizeof *s->data);
    if (!s->data) { free(s); return NULL; }
    return s;
}

void st_destroy(Stack *s)
{
    if (!s) return;
    free(s->data);
    free(s);
}

StStatus st_push(Stack *s, int value)
{
    if (!s) return ST_NULL;
    if (s->top == s->capacity) {
        int *p = realloc(s->data, 2 * s->capacity * sizeof *p);
        if (!p) return ST_NOMEM;       /* old block is still valid */
        s->data = p;
        s->capacity *= 2;
    }
    s->data[s->top++] = value;
    return ST_OK;
}

StStatus st_pop(Stack *s, int *out)
{
    if (!s || !out) return ST_NULL;
    if (s->top == 0) return ST_EMPTY;
    *out = s->data[--s->top];
    return ST_OK;
}

StStatus st_peek(const Stack *s, int *out)
{
    if (!s || !out) return ST_NULL;
    if (s->top == 0) return ST_EMPTY;
    *out = s->data[s->top - 1];
    return ST_OK;
}

size_t st_size(const Stack *s) { return s ? s->top : 0; }
int st_is_empty(const Stack *s) { return st_size(s) == 0; }
