/* This file must NOT compile: struct Stack is opaque outside stack.c. */
#include "stack.h"

int main(void)
{
    Stack *s = st_create();
    return (int)s->top;
}
