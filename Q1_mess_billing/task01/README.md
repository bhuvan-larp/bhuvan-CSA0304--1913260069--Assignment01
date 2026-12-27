# Task 1: Read records and report malformed lines

`task01.c` loads `inputs/mess.txt` into a dynamic array of `MealRecord` structures (code in `common/mess.c`).
A line is rejected, with its line number and reason, if it has a missing or extra field, a bad id, a name of 30 characters or more, a meal type other than B, L or D, or a negative quantity or rate.
Names are single words, because fields are separated by spaces.
