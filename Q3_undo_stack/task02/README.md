# Task 2: stack.c

`common/stack.c` defines `struct Stack` (data pointer, top, capacity). The array starts at 4 and doubles when full. `top` is the number of stored items. If `realloc` fails, the old block is kept.
