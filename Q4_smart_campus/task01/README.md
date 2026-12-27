# Task 1: Sizes, limits and unsigned wrap-around

Limits come from `limits.h` and `float.h`. Unsigned arithmetic is modular, so the maximum plus 1 gives 0. Sizes such as `long` differ between platforms (8 bytes on 64-bit Linux, 4 on Windows).
