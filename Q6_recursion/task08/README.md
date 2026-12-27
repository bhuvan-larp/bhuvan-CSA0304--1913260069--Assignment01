# Task 8: Recursion vs iteration

| Aspect | Recursion | Iteration |
|---|---|---|
| Time | Same order, plus call overhead; repeated sub-problems can explode | Usually a smaller constant |
| Space | One frame per level | Usually O(1) |
| Clarity | Natural for trees, Hanoi, divide and conquer | Natural for linear repetition |
| Risk | Stack overflow at large depth | Infinite loop |

**Tail-call optimisation:** when a call is the last action of a function, nothing in the current frame is needed afterwards, so the compiler can reuse the frame and jump instead of calling. The recursion then uses constant stack.
**C does not guarantee it.** The C standard says nothing about how calls use the stack. It is an optimisation that depends on the compiler and flags (GCC usually applies it at -O2, not at -O0), so portable code must not rely on it.
