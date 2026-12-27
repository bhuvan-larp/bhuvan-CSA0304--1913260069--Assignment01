# Task 12: Member order and padding

Orders tried: the original plus three reorderings (see output).

- **Least padding:** the original order (id, name, meal, qty, rate) and "id, qty, rate, name, meal" tie at 44 bytes with 1 padding byte each. In the first the byte sits before `qty`; in the second it is tail padding.
- Putting `name` or `meal` before `id` forces extra padding and gives 48 bytes.
