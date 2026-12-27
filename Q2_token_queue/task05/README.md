# Task 5: Axioms of the Queue ADT

| Axiom | Statement | Why the code satisfies it |
|---|---|---|
| A1 | IsEmpty(Create()) = true | `q_create` sets size to 0 |
| A2 | IsEmpty(Enqueue(q, x)) = false, for q not full | enqueue increments size |
| A3 | Front(Enqueue(Create(), x)) = x | the first element is stored at front (head) |
| A4 | Front(Enqueue(q, y)) = Front(q), for q not empty | enqueue changes only rear (tail) |

`task05.c` checks all four on both implementations (see output). A test run shows the axioms hold for these inputs; it is not a proof.
