# Task 7: Static (array) vs dynamic (linked) storage

| Aspect | Array | Linked |
|---|---|---|
| Size flexibility | Fixed unless reallocated | Grows and shrinks node by node |
| Access to element i | O(1) | O(i) |
| Insert at front | O(n) shifts | O(1) |
| Insert at middle | O(n) shifts | O(n) hops, O(1) link change |
| Insert at end | O(1) if space | O(n), or O(1) with a tail pointer |
| Memory overhead | None per element; unused slots may be reserved | A pointer (plus padding and allocator data) per element |
| Locality | Contiguous, cache friendly | Scattered |
