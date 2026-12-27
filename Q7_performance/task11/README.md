# Task 11: Doubling ratios

Expected: about 2 for linear search, a little over 1 for binary search and about 4 for insertion sort.
Typical reasons for deviation: once the array no longer fits in a cache level, each access costs more, so ratios rise above the theory; very short operations are affected by timer resolution and CPU frequency changes; and binary search grows by one extra probe per doubling, so its ratio is slightly above 1.
