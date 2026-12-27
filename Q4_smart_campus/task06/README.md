# Task 6: Linear vs non-linear structures

| Aspect | Linear | Non-linear |
|---|---|---|
| Relation between elements | One predecessor and one successor (ends excepted) | One-to-many or many-to-many |
| Levels | Single level | Hierarchical or networked |
| Traversal | One pass, in sequence | DFS, BFS, preorder and so on; several orders |
| Visit control | Position or next pointer is enough | Needs a stack or queue, and visited marks for graphs |
| Implementation | Simpler | More complex |
| Typical use | Undo history, waiting line, list of readings | Department hierarchy, campus map |
