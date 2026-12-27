# Task 3: Timing harness

`time_per_op()` repeats an operation until at least 0.1 s of CPU time has passed, then divides by the repeat count. `make_input()` builds sorted, reverse-sorted and random register numbers. For sorting, the time includes copying the input, which is O(n) and small beside the sort.
