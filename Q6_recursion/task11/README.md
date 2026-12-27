# Task 11: Where deep recursion fails

Each case runs in its own process so that a crash does not stop the others. A crash shows as a non-zero exit (segmentation fault).

- **-O0:** every call keeps its frame, for both versions, so once depth x frame size passes the stack limit the program crashes.
- **tail, -O2:** GCC turns the tail call into a jump, so the stack does not grow.
- **plain, -O2:** GCC may also convert this simple sum into a loop. That is a compiler transformation, not a language guarantee.

The limit is about 8 MB by default on Linux and about 1 MB on Windows, so the failing n differs between systems.
