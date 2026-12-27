# Task 8: Choosing structures

| Need | Structure | Justification |
|---|---|---|
| Undo history | Stack | The latest action is undone first (LIFO) |
| Bus-route map | Graph (adjacency list) | Stops connect many-to-many and the graph is sparse |
| Class hierarchy | Tree | Each class has one parent and many children (single inheritance) |
| Roll-number lookup | Hash table (or sorted array with binary search) | O(1) average by key; a sorted array gives O(log n) |
| Token system | Queue | Served in order of arrival (FIFO) |
