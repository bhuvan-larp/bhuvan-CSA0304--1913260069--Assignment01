# Task 3: main.c and bad.c

`main.c` replays `inputs/edits.txt` through `stack.h` only. `bad.c` tries to read `s->top`; the compiler rejects it because the type is incomplete there. The captured error is in the output.
