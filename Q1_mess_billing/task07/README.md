# Task 7: Array of structures vs parallel arrays

| Aspect | Array of structures | Parallel arrays |
|---|---|---|
| Access pattern | All fields of one record are adjacent; good for printing a record | Each field is contiguous; good for scanning a few fields |
| Cache use when billing | Loads name and meal although billing ignores them | Loads only id, qty and rate |
| Memory | 44 bytes per record, including 1 padding byte | 12 bytes for id, qty, rate; adding name and meal would give 43 with no padding |
| Insert and delete | One move per record | Every array must be updated in step |
| Code clarity | One type, one index, easy to pass to functions | Several arrays that can silently go out of step |

For this program the array of structures is the clearer choice. Parallel arrays pay off when large scans read only a few fields.
