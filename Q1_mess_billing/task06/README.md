# Task 6: Memory layout of MealRecord

Member order: id, name[30], meal, qty, rate (int = 4, float = 4, alignment 4).

```
offset  0         4                              34     35  36        40        44
        +---------+------------------------------+------+---+---------+---------+
        | id (4)  | name (30)                    | meal |pad| qty (4) |rate (4) |
        |         |                              | (1)  |(1)|         |         |
        +---------+------------------------------+------+---+---------+---------+
```

Total size is 44 bytes. There is one padding byte at offset 35, so that `qty` starts on a multiple of 4. These offsets match the Task 4 output.
