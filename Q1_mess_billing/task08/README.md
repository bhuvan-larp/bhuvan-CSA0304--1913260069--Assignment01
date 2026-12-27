# Task 8: Data structure = organisation + operations

The **organisation** is a contiguous array of `MealRecord`, a count `n` and a capacity `cap`. The organisation alone does not say how the data may be used. The **operations** do:

| Operation | Function | How the organisation affects it | Cost |
|---|---|---|---|
| Insert at end | `db_insert` | Write at index n; double the array when full | O(1) amortised |
| Search by id | `db_search` | Records are unsorted, so scan from the start | O(n) |
| Delete at index | `db_delete` | Contiguity forces later records to shift left | O(n) |

Changing the organisation (for example to a list or a sorted array) changes the cost and code of these operations, even though the data is the same. That is why a data structure is both.
