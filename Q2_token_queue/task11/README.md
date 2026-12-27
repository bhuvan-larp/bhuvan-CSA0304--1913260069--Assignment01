# Task 11: Timing 100,000 and 1,000,000 pairs

Each pair is one enqueue followed by one dequeue, so the queue stays at length 0 or 1. The mean of 5 runs is measured with `clock()`.
The list calls `malloc` and `free` once per pair, while the array only updates indexes. Compare the "ns per pair" columns in your own output.
