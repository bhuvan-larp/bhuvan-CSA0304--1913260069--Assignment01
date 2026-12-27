# Task 6: Trace of the circular queue (capacity 5)

Start: front = 0, rear = -1, size = 0.

| # | Operation | Result | front | rear | size | Queue (front to rear) |
|---|---|---|---|---|---|---|
| 1 | ENQ 101 | ok | 0 | 0 | 1 | 101 |
| 2 | ENQ 102 | ok | 0 | 1 | 2 | 101 102 |
| 3 | ENQ 103 | ok | 0 | 2 | 3 | 101 102 103 |
| 4 | ENQ 104 | ok | 0 | 3 | 4 | 101 102 103 104 |
| 5 | ENQ 105 | ok | 0 | 4 | 5 | 101 102 103 104 105 |
| 6 | ENQ 106 | FULL | 0 | 4 | 5 | 101 102 103 104 105 |
| 7 | DEQ | 101 | 1 | 4 | 4 | 102 103 104 105 |
| 8 | DEQ | 102 | 2 | 4 | 3 | 103 104 105 |
| 9 | ENQ 106 | ok | 2 | 0 | 4 | 103 104 105 106 |
| 10 | ENQ 107 | ok | 2 | 1 | 5 | 103 104 105 106 107 |
| 11 | DEQ | 103 | 3 | 1 | 4 | 104 105 106 107 |

Step 9 is the wrap-around: rear moves from 4 back to 0.
