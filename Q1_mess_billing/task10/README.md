# Task 10: Edge cases

| Case | Expected behaviour |
|---|---|
| Empty file | 0 records, no bills, no crash |
| Missing field | Line rejected with its number; other lines still billed |
| Quantity 0 | Accepted; adds Rs 0 |
| Negative rate | Line rejected |
| 40-character name | Line rejected, so the 30-byte buffer cannot overflow |
