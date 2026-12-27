# Task 12: Adjacency matrix vs list, V = 100, E = 300

Assumptions: 4-byte int, 8-byte pointer, so `Adj` is 16 bytes with padding. Matrix: 100 x 100 x 4 = 40,000 bytes. List: 100 x 8 + 600 x 16 = 10,400 bytes. The program verifies both by adding up the bytes it requests; allocator overhead is not counted. A char matrix (10,000 bytes) would be slightly smaller than the list, so the element type matters.
