# Task 12: Bytes for 1,000 waiting tokens

Expected on a 64-bit system with 4-byte int:

| Implementation | Calculation | Bytes |
|---|---|---|
| Circular array | 1000 x 4 + front, rear, size (3 x 4) | 4,012 |
| Linked list | 1000 x 16 (node with padding) + header 24 | 16,024 |

The program output verifies these with `sizeof`. The list figure excludes the allocator's own bookkeeping, which adds more per node.
