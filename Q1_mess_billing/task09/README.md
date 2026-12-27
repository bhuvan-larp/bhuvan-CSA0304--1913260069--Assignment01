# Task 9: Files of 10, 1,000 and 10,000 records

The table is in the output below. Both layouts grow linearly with the number of records. The struct layout uses 44 bytes per record. The parallel layout uses 12, but it holds only the three fields needed for billing, so the comparison is not like for like.
The inputs are `inputs/mess_10.txt`, `mess_1000.txt` and `mess_10000.txt` (generated with a fixed seed).
