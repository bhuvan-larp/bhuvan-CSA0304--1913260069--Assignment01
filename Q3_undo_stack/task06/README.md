# Task 6: Heap before and after one growth step

Before the 5th push (capacity 4, full):

```
   main.c                 HEAP
   s  -------->  [ Stack | data --+ | top=4 | capacity=4 ]
                                  |
                                  +--> [ a | b | c | d ]                (4 ints)
```

After `realloc` and the push:

```
   s  -------->  [ Stack | data --+ | top=5 | capacity=8 ]
                                  |
                                  +--> [ a | b | c | d | e | - | - | - ] (8 ints)

   old 4-int block: freed by realloc if the data moved
```

| Block | Allocated by | Freed by |
|---|---|---|
| Stack struct | `st_create` (malloc) | `st_destroy` |
| data array (first) | `st_create` (malloc) | `realloc` on growth, or `st_destroy` |
| data array (grown) | `st_push` (realloc) | `st_destroy` |

The caller (`main.c`) never calls `free` on these blocks; it only calls `st_destroy`. The Stack struct itself does not move.
