# Task 8: Space complexity and time-space trade-off

| Algorithm | Input | Auxiliary | Recursion stack |
|---|---|---|---|
| Linear search | O(n) | O(1) | none |
| Binary search (loop) | O(n) | O(1) | none |
| Binary search (recursive) | O(n) | O(1) per frame | O(log n) |
| Insertion sort | O(n) | O(1) | none |
| Selection sort | O(n) | O(1) | none |

**Trade-off example:** a table indexed by register number (or a hash table) answers a look-up in O(1) average time, but needs extra memory beyond the records. Sorting plus binary search uses almost no extra memory and takes O(log n) per look-up.
