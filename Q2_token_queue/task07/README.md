# Task 7: Comparison of the implementations

| Aspect | Circular array | Linked list |
|---|---|---|
| Capacity limit | Fixed at compile time (N) | Limited by heap memory (here capped at N to match the spec) |
| Memory per element | 4 bytes | sizeof(Node), 16 bytes on a 64-bit system, plus allocator overhead |
| Enqueue / dequeue | O(1), no allocation | O(1), one malloc or free each |
| Failure mode | Returns Q_FULL | Returns Q_FULL at the cap, Q_NOMEM if malloc fails |
| Unused memory | Empty slots stay reserved | None; nodes exist only for waiting tokens |
