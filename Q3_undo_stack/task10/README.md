# Task 10: Memory check

The program is built with `-fsanitize=address` and run twice: normally (no report, so no leak) and with `-DNO_DESTROY`, which skips `st_destroy` (LeakSanitizer reports the blocks). AddressSanitizer is available with GCC and Clang on Linux and macOS (leak detection is Linux only by default), but not with MinGW on Windows.
