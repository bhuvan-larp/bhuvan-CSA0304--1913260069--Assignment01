# Task 5: Header, source, include guards and opaque type

- **Header (`stack.h`)** is the interface: types and prototypes that other files may use.
- **Source (`stack.c`)** is the implementation: the struct layout and function bodies.
- **Include guards** (`#ifndef STACK_H ... #endif`) make a second inclusion empty, so declarations are not repeated.
- **Opaque typedef:** `typedef struct Stack Stack;` tells the compiler that the type exists but not what is inside. Other files can hold a `Stack *`, but cannot read members or create one by value, because the size is unknown.

```
                 +-------------------+
                 |      stack.h      |   interface
                 | opaque Stack,     |
                 | enum, prototypes  |
                 +-------------------+
                  ^                 ^
         #include |                 | #include
                  |                 |
        +---------+------+   +------+----------+
        |     main.c     |   |     stack.c     |
        |  editor logic  |   |  struct Stack,  |
        |                |   |  function code  |
        +---------+------+   +------+----------+
                  |                 |
                  v                 v
               main.o  --- link --- stack.o  --> editor
```
