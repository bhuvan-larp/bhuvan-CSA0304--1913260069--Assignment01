# Task 11: Traversal time: array vs linked list

Both traversals are O(n). Differences come from memory behaviour: array elements are adjacent, so one cache line holds many of them and the hardware can prefetch; each list node is larger and the next address is known only after loading the current node.
Nodes allocated one after another often sit close together, so a fresh list, as here, shows a smaller gap than a list built over a long run. See your own ratio column.
