#ifndef STACK_H
#define STACK_H
#include <stddef.h>

typedef struct Stack Stack;            /* opaque: layout is private */

typedef enum { ST_OK, ST_EMPTY, ST_NOMEM, ST_NULL } StStatus;

Stack   *st_create(void);              /* NULL if out of memory */
void     st_destroy(Stack *s);         /* NULL is allowed */
StStatus st_push(Stack *s, int value);
StStatus st_pop(Stack *s, int *out);
StStatus st_peek(const Stack *s, int *out);
size_t   st_size(const Stack *s);
int      st_is_empty(const Stack *s);
#endif
