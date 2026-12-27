# Task 11: Doubling vs +10 growth

The table counts resize calls and the elements each resize has to move. Timing is given twice: with an explicit malloc, copy and free (every copy really happens) and with `realloc`, which can often enlarge a block in place and so hide much of the cost.
