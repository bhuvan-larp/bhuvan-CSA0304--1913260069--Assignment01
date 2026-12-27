# Task 9: Wrap-around and floating-point equality

- `unsigned char 255 + 1` is computed as int 256, then converted to 8 bits, giving 0.
- `UINT_MAX + 1` is 0 because unsigned arithmetic is modulo 2^N.
- In **double**, 0.1, 0.2 and 0.3 cannot be stored exactly in binary, and 0.1 + 0.2 rounds to a value slightly above the stored 0.3, so `==` is false.
- In **float** the rounding errors happen to give the same value on both sides, so `==` is true. This is luck, not accuracy. Compare floating-point numbers with a tolerance.
