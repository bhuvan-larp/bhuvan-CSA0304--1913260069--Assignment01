# Task 11: Row order vs column order

Both loops add the same 16.7 million ints (64 MB). Row order walks memory sequentially and uses every int of each cache line. Column order jumps 16,384 bytes each step, which causes many more cache and TLB misses. See the measured ratio in your output.
